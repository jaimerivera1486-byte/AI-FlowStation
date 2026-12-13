#pragma once
// Replaces burner_ipc.py entirely — pure C++ Unix socket IPC
// No GIL, no per-connection threads, epoll-driven

#include <cstdint>
#include <cstring>
#include <functional>
#include <string>
#include <atomic>
#include <thread>
#include <array>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <sys/epoll.h>

namespace burner {

constexpr size_t IPC_FRAME_HEADER = 5; // 1 opcode + 4 length
constexpr size_t IPC_MAX_PAYLOAD  = 65536;
constexpr size_t IPC_MAX_CLIENTS  = 256;

enum class OpCode : uint8_t {
    PING           = 0x01,
    PONG           = 0x02,
    TOKEN_REQUEST  = 0x10,
    TOKEN_RESPONSE = 0x11,
    WIPE_REQUEST   = 0x20,
    WIPE_RESPONSE  = 0x21,
    BURN_SIGNAL    = 0x30,
    ERROR          = 0xFF
};

struct IPCFrame {
    OpCode   opcode;
    uint32_t length;           // big-endian on wire
    uint8_t  payload[IPC_MAX_PAYLOAD];
};

// Encode frame to wire format — returns bytes written
inline size_t encode_frame(const IPCFrame& f, uint8_t* out) {
    out[0] = static_cast<uint8_t>(f.opcode);
    // Big-endian length
    out[1] = (f.length >> 24) & 0xFF;
    out[2] = (f.length >> 16) & 0xFF;
    out[3] = (f.length >>  8) & 0xFF;
    out[4] = (f.length      ) & 0xFF;
    if (f.length > 0)
        memcpy(out + IPC_FRAME_HEADER, f.payload, f.length);
    return IPC_FRAME_HEADER + f.length;
}

// Per-connection recv state — no heap allocation
struct ConnState {
    int      fd        = -1;
    bool     active    = false;
    uint8_t  rbuf[IPC_MAX_PAYLOAD + IPC_FRAME_HEADER];
    size_t   rlen      = 0;   // bytes buffered
};

using IPCHandler = std::function<void(int fd, const IPCFrame&)>;

class BurnerIPC {
public:
    explicit BurnerIPC(const char* path) : path_(path) {}
    ~BurnerIPC() { stop(); }

    void set_handler(IPCHandler h) { handler_ = h; }

    bool start() {
        // Clean up stale socket
        unlink(path_.c_str());

        sock_ = socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK, 0);
        if (sock_ < 0) return false;

        struct sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        strncpy(addr.sun_path, path_.c_str(), sizeof(addr.sun_path)-1);

        if (bind(sock_, (struct sockaddr*)&addr, sizeof(addr)) < 0)
            return false;
        if (listen(sock_, 64) < 0)
            return false;

        running_ = true;
        thread_  = std::thread(&BurnerIPC::event_loop, this);
        return true;
    }

    void stop() {
        running_ = false;
        if (sock_ >= 0) { close(sock_); sock_ = -1; }
        if (thread_.joinable()) thread_.join();
        unlink(path_.c_str());
    }

    // Send response back to a client fd
    void send_frame(int fd, const IPCFrame& frame) {
        uint8_t wire[IPC_FRAME_HEADER + IPC_MAX_PAYLOAD];
        size_t  len = encode_frame(frame, wire);
        send(fd, wire, len, MSG_NOSIGNAL);
    }

private:
    std::string  path_;
    int          sock_    = -1;
    std::atomic<bool> running_{false};
    std::thread  thread_;
    IPCHandler   handler_;

    // Fixed pool — no heap per connection
    std::array<ConnState, IPC_MAX_CLIENTS> conns_;

    ConnState* find_free_slot() {
        for (auto& c : conns_)
            if (!c.active) return &c;
        return nullptr;
    }

    ConnState* find_by_fd(int fd) {
        for (auto& c : conns_)
            if (c.active && c.fd == fd) return &c;
        return nullptr;
    }

    void event_loop() {
        int epfd = epoll_create1(0);

        // Watch the listen socket
        struct epoll_event ev{};
        ev.events  = EPOLLIN;
        ev.data.fd = sock_;
        epoll_ctl(epfd, EPOLL_CTL_ADD, sock_, &ev);

        struct epoll_event events[64];

        while (running_) {
            int n = epoll_wait(epfd, events, 64, 100);
            for (int i = 0; i < n; ++i) {
                int fd = events[i].data.fd;

                if (fd == sock_) {
                    // Accept new connections
                    while (true) {
                        int cfd = accept4(sock_, nullptr, nullptr,
                                          SOCK_NONBLOCK);
                        if (cfd < 0) break;

                        ConnState* slot = find_free_slot();
                        if (!slot) { close(cfd); continue; }

                        slot->fd     = cfd;
                        slot->active = true;
                        slot->rlen   = 0;

                        ev.events  = EPOLLIN | EPOLLET;
                        ev.data.fd = cfd;
                        epoll_ctl(epfd, EPOLL_CTL_ADD, cfd, &ev);
                    }
                } else {
                    // Data from client
                    handle_data(fd);
                }
            }
        }
        close(epfd);
    }

    void handle_data(int fd) {
        ConnState* c = find_by_fd(fd);
        if (!c) return;

        // Drain socket
        while (true) {
            ssize_t bytes = recv(fd,
                                 c->rbuf + c->rlen,
                                 sizeof(c->rbuf) - c->rlen,
                                 MSG_DONTWAIT);
            if (bytes <= 0) {
                if (bytes == 0 ||
                    (errno != EAGAIN && errno != EWOULDBLOCK)) {
                    // Connection closed
                    close(fd);
                    c->active = false;
                    c->rlen   = 0;
                }
                break;
            }
            c->rlen += bytes;

            // Parse complete frames
            size_t off = 0;
            while (off + IPC_FRAME_HEADER <= c->rlen) {
                uint32_t plen =
                    ((uint32_t)c->rbuf[off+1] << 24) |
                    ((uint32_t)c->rbuf[off+2] << 16) |
                    ((uint32_t)c->rbuf[off+3] <<  8) |
                    ((uint32_t)c->rbuf[off+4]);

                if (off + IPC_FRAME_HEADER + plen > c->rlen)
                    break; // incomplete frame

                IPCFrame frame{};
                frame.opcode = static_cast<OpCode>(c->rbuf[off]);
                frame.length = plen;
                if (plen > 0)
                    memcpy(frame.payload,
                           c->rbuf + off + IPC_FRAME_HEADER,
                           plen);

                if (handler_) handler_(fd, frame);

                off += IPC_FRAME_HEADER + plen;
            }

            // Shift leftover
            if (off > 0 && off < c->rlen) {
                memmove(c->rbuf, c->rbuf + off, c->rlen - off);
                c->rlen -= off;
            } else if (off >= c->rlen) {
                c->rlen = 0;
            }
        }
    }
};

} // namespace burner
