#pragma once
#include <cstring>
#include <condition_variable>
#include <cstring>
#include <condition_variable>
// ═══════════════════════════════════════════════════════════════════
//  FC_FLOW MESH — SOVEREIGN SOCKET LAYER
//  mesh_socket.hpp
//
//  Covers:
//    - Unix domain sockets (AF_UNIX) for all internal room comms
//    - TCP + AEAD gate for external ingress only
//    - Full socket tuning (buffers, reuse, nodelay, quickack)
//    - Per-core sharded epoll workers
//    - Abstract namespace sockets (no filesystem file, auto-cleanup)
//    - ChaCha20-Poly1305 AEAD for TCP gate
//    - Nonce + replay window protection
//    - Tiered connection priority (Room 0 > Room 3 > standard)
// ═══════════════════════════════════════════════════════════════════

#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <functional>
#include <unordered_map>
#include <unordered_set>
#include <mutex>
#include <chrono>
#include <cstdint>
#include <deque>

#include <sys/socket.h>
#include <sys/un.h>
#include <sys/epoll.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

#include "../src/burners/ram_wiper.hpp"

namespace mesh {

// ───────────────────────────────────────────────────────────────────
//  CONSTANTS
// ───────────────────────────────────────────────────────────────────

static constexpr int    SOCK_BUF_SIZE        = 4 * 1024 * 1024;
static constexpr int    LISTEN_BACKLOG       = 4096;
static constexpr int    EPOLL_BATCH          = 64;
static constexpr int    MAX_CONNS_PER_ROOM   = 1024;
static constexpr int64_t NONCE_WINDOW_MS     = 30000; // 30 seconds
static constexpr size_t  NONCE_CACHE_MAX     = 8192;
static constexpr size_t  AEAD_KEY_LEN        = 32;
static constexpr size_t  AEAD_NONCE_LEN      = 12;
static constexpr size_t  AEAD_TAG_LEN        = 16;
static constexpr char   ABSTRACT_PREFIX[]    = "\0sovereign_";

// ───────────────────────────────────────────────────────────────────
//  ROOM IDENTIFIERS
// ───────────────────────────────────────────────────────────────────

enum class RoomID : uint8_t {
    SCRAMBLE = 0,
    ROOM0    = 1,
    ROOM1    = 2,
    ROOM2    = 3,
    ROOM3    = 4,
    ROOM4    = 5,
    ROOM5    = 6,
    EXTERNAL = 99,
};

enum class ConnPriority : uint8_t {
    AUTHORITY  = 0,
    EMERGENCY  = 1,
    STANDARD   = 2,
    GATE       = 3,
};

// ───────────────────────────────────────────────────────────────────
//  SOCKET TUNING
// ───────────────────────────────────────────────────────────────────

inline void tune_socket(int fd, bool is_tcp_gate = false) {
    int buf = SOCK_BUF_SIZE;
    setsockopt(fd, SOL_SOCKET, SO_RCVBUF, &buf, sizeof(buf));
    setsockopt(fd, SOL_SOCKET, SO_SNDBUF, &buf, sizeof(buf));

    int reuse = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    int flags = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);

#ifdef SO_REUSEPORT
    if (is_tcp_gate) {
        int flag = 1;
        setsockopt(fd, SOL_SOCKET, SO_REUSEPORT, &flag, sizeof(flag));
    }
#endif

    if (is_tcp_gate) {
        int flag = 1;
        setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &flag, sizeof(flag));
#ifdef TCP_QUICKACK
        setsockopt(fd, IPPROTO_TCP, TCP_QUICKACK, &flag, sizeof(flag));
#endif
    }
}

// ───────────────────────────────────────────────────────────────────
//  ABSTRACT UNIX SOCKET PATH BUILDER
// ───────────────────────────────────────────────────────────────────

struct SocketPath {
    sockaddr_un addr{};
    socklen_t   len = 0;

    static SocketPath for_room(RoomID id) {
        SocketPath p;
        p.addr.sun_family = AF_UNIX;

        const char* name = nullptr;
        switch (id) {
            case RoomID::SCRAMBLE: name = "scramble";  break;
            case RoomID::ROOM0:    name = "room0";     break;
            case RoomID::ROOM1:    name = "room1";     break;
            case RoomID::ROOM2:    name = "room2";     break;
            case RoomID::ROOM3:    name = "room3";     break;
            case RoomID::ROOM4:    name = "room4";     break;
            case RoomID::ROOM5:    name = "room5";     break;
            default:               name = "unknown";   break;
        }

        std::string full = std::string("\0", 1) + "sovereign_" + name;
        std::memcpy(p.addr.sun_path, full.data(), full.size());
        p.len = offsetof(sockaddr_un, sun_path) + full.size();
        return p;
    }
};

// ───────────────────────────────────────────────────────────────────
//  AEAD CRYPTO (ChaCha20-Poly1305)
// ───────────────────────────────────────────────────────────────────

class AeadCipher {
public:
    explicit AeadCipher(const uint8_t* key, size_t key_len) {
        if (key_len != AEAD_KEY_LEN)
            throw std::runtime_error("AEAD: invalid key length");
        std::memcpy(key_, key, AEAD_KEY_LEN);
    }

    ~AeadCipher() {
        mesh::RAMWiper::secure_zero(key_, AEAD_KEY_LEN);
    }

    std::vector<uint8_t> encrypt(const uint8_t* plain, size_t plain_len) const {
        uint8_t nonce[AEAD_NONCE_LEN];
        if (RAND_bytes(nonce, AEAD_NONCE_LEN) != 1)
            throw std::runtime_error("RAND_bytes failed");

        std::vector<uint8_t> out(AEAD_NONCE_LEN + plain_len + AEAD_TAG_LEN);
        std::memcpy(out.data(), nonce, AEAD_NONCE_LEN);

        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        if (!ctx) throw std::runtime_error("EVP_CIPHER_CTX_new failed");

        int outlen = 0;
        if (EVP_EncryptInit_ex(ctx, EVP_chacha20_poly1305(), nullptr, key_, nonce) != 1) {
            EVP_CIPHER_CTX_free(ctx); throw std::runtime_error("EVP_EncryptInit_ex failed");
        }
        if (plain_len > 0) {
            if (EVP_EncryptUpdate(ctx, out.data() + AEAD_NONCE_LEN, &outlen, plain, static_cast<int>(plain_len)) != 1) {
                EVP_CIPHER_CTX_free(ctx); throw std::runtime_error("EVP_EncryptUpdate failed");
            }
        }
        int tmplen = 0;
        if (EVP_EncryptFinal_ex(ctx, out.data() + AEAD_NONCE_LEN + outlen, &tmplen) != 1) {
            EVP_CIPHER_CTX_free(ctx); throw std::runtime_error("EVP_EncryptFinal_ex failed");
        }
        EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_GET_TAG, AEAD_TAG_LEN, out.data() + AEAD_NONCE_LEN + plain_len);
        EVP_CIPHER_CTX_free(ctx);
        return out;
    }

    std::vector<uint8_t> decrypt(const uint8_t* in, size_t in_len) const {
        if (in_len < AEAD_NONCE_LEN + AEAD_TAG_LEN) return {};

        const uint8_t* nonce      = in;
        const uint8_t* ciphertext = in + AEAD_NONCE_LEN;
        size_t ct_len = in_len - AEAD_NONCE_LEN - AEAD_TAG_LEN;
        const uint8_t* tag = in + AEAD_NONCE_LEN + ct_len;

        std::vector<uint8_t> plain(ct_len);
        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        if (!ctx) return {};

        if (EVP_DecryptInit_ex(ctx, EVP_chacha20_poly1305(), nullptr, key_, nonce) != 1) {
            EVP_CIPHER_CTX_free(ctx); return {};
        }
        int outlen = 0;
        if (ct_len > 0) {
            if (EVP_DecryptUpdate(ctx, plain.data(), &outlen, ciphertext, static_cast<int>(ct_len)) != 1) {
                EVP_CIPHER_CTX_free(ctx); return {};
            }
        }
        EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_SET_TAG, AEAD_TAG_LEN, const_cast<uint8_t*>(tag));
        int ok = EVP_DecryptFinal_ex(ctx, plain.data() + outlen, &outlen);
        EVP_CIPHER_CTX_free(ctx);
        if (ok != 1) return {};
        return plain;
    }

private:
    uint8_t key_[AEAD_KEY_LEN]{};
};

// ───────────────────────────────────────────────────────────────────
//  NONCE STORE — deque + map bounded cache
// ───────────────────────────────────────────────────────────────────

class NonceStore {
public:
    NonceStore() {}

    bool check_and_store(const std::string& nonce, int64_t timestamp_ms) {
        int64_t now = now_ms();
        if (std::llabs(now - timestamp_ms) > NONCE_WINDOW_MS)
            return false;

        std::lock_guard<std::mutex> lk(lock_);

        if (map_.find(nonce) != map_.end()) return false;

        // Prune if at capacity — remove oldest first
        if (deque_.size() >= NONCE_CACHE_MAX) {
            const std::string& old = deque_.front();
            map_.erase(old);
            deque_.pop_front();
        }

        deque_.push_back(nonce);
        map_[nonce] = timestamp_ms;
        return true;
    }

private:
    std::mutex lock_;
    std::deque<std::string> deque_;
    std::unordered_map<std::string, int64_t> map_;

    static int64_t now_ms() {
        using namespace std::chrono;
        return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
    }
};

// ───────────────────────────────────────────────────────────────────
//  ROOM SOCKET — base class
// ───────────────────────────────────────────────────────────────────

class RoomSocket {
public:
    using Handler = std::function<void(int client_fd, const std::string& data)>;

    explicit RoomSocket(RoomID id)
        : id_(id), path_(SocketPath::for_room(id)), running_(false), server_fd_(-1) {}
    virtual ~RoomSocket() { shutdown(); }

    bool create() {
        server_fd_ = socket(AF_UNIX, SOCK_STREAM, 0);
        if (server_fd_ < 0) return false;
        tune_socket(server_fd_, false);
        if (bind(server_fd_, reinterpret_cast<sockaddr*>(&path_.addr), path_.len) < 0) return false;
        if (listen(server_fd_, LISTEN_BACKLOG) < 0) return false;
        return true;
    }

    int connect_to(RoomID target) {
        auto target_path = SocketPath::for_room(target);
        int fd = socket(AF_UNIX, SOCK_STREAM, 0);
        if (fd < 0) return -1;
        tune_socket(fd, false);
        if (::connect(fd, reinterpret_cast<sockaddr*>(&target_path.addr), target_path.len) < 0) {
            close(fd); return -1;
        }
        return fd;
    }

    bool send_data(int fd, const std::string& data) {
        uint32_t len = static_cast<uint32_t>(data.size());
        uint32_t be = htonl(len);
        if (::send(fd, &be, sizeof(be), MSG_NOSIGNAL) < 0) return false;
        if (::send(fd, data.data(), len, MSG_NOSIGNAL) < 0) return false;
        return true;
    }

    std::string recv_data(int fd) {
        uint32_t be = 0;
        if (recv_exact(fd, &be, sizeof(be)) < 0) return {};
        uint32_t len = ntohl(be);
        if (len == 0 || len > 65536) return {};
        std::string buf(len, '\0');
        if (recv_exact(fd, &buf[0], len) < 0) return {};
        return buf;
    }

    void shutdown() {
        running_.store(false);
        for (auto& t : workers_) if (t.joinable()) t.join();
        workers_.clear();
        if (server_fd_ >= 0) { close(server_fd_); server_fd_ = -1; }
    }

    RoomID id() const { return id_; }

protected:
    RoomID              id_;
    SocketPath          path_;
    std::atomic<bool>   running_;
    int                 server_fd_;
    std::vector<std::thread> workers_;

    void start_workers(int num_workers, Handler handler) {
        running_.store(true);
        for (int i = 0; i < num_workers; ++i) {
            workers_.emplace_back(&RoomSocket::epoll_worker, this, handler);
        }
    }

private:
    void epoll_worker(Handler handler) {
        int epfd = epoll_create1(EPOLL_CLOEXEC);
        if (epfd < 0) return;
        epoll_event ev{}; ev.events = EPOLLIN | EPOLLET; ev.data.fd = server_fd_;
        epoll_ctl(epfd, EPOLL_CTL_ADD, server_fd_, &ev);
        std::vector<epoll_event> events(EPOLL_BATCH);
        while (running_.load()) {
            int n = epoll_wait(epfd, events.data(), EPOLL_BATCH, 100);
            for (int i = 0; i < n; ++i) {
                if (events[i].data.fd == server_fd_) accept_all(epfd, events[i]);
                else handle_data(epfd, events[i], handler);
            }
        }
        close(epfd);
    }

    void accept_all(int epfd, const epoll_event& ev) {
        while (true) {
            int client_fd = accept4(server_fd_, nullptr, nullptr, SOCK_NONBLOCK | SOCK_CLOEXEC);
            if (client_fd < 0) break;
            tune_socket(client_fd, false);
            epoll_event cev{}; cev.events = EPOLLIN | EPOLLET | EPOLLHUP | EPOLLERR; cev.data.fd = client_fd;
            epoll_ctl(epfd, EPOLL_CTL_ADD, client_fd, &cev);
        }
    }

    void handle_data(int epfd, const epoll_event& ev, Handler& handler) {
        int fd = ev.data.fd;
        if (ev.events & (EPOLLHUP | EPOLLERR)) { epoll_ctl(epfd, EPOLL_CTL_DEL, fd, nullptr); close(fd); return; }
        std::string data = recv_data(fd);
        if (data.empty()) { epoll_ctl(epfd, EPOLL_CTL_DEL, fd, nullptr); close(fd); return; }
        handler(fd, data);
    }

    ssize_t recv_exact(int fd, void* buf, size_t len) {
        size_t received = 0; char* ptr = static_cast<char*>(buf);
        while (received < len) {
            ssize_t r = recv(fd, ptr + received, len - received, 0);
            if (r <= 0) return -1; received += r;
        }
        return received;
    }
};

// ───────────────────────────────────────────────────────────────────
//  TCP GATE SOCKET — external ingress only (Room 1)
// ───────────────────────────────────────────────────────────────────

class TcpGateSocket {
public:
    using Handler = std::function<void(int client_fd, const std::vector<uint8_t>& plaintext)>;

    TcpGateSocket(uint16_t port, const uint8_t* aead_key, size_t key_len)
        : port_(port), cipher_(aead_key, key_len), server_fd_(-1), running_(false) {}

    ~TcpGateSocket() { shutdown(); }

    bool create() {
        server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
        if (server_fd_ < 0) return false;
        tune_socket(server_fd_, true);
        sockaddr_in addr{}; addr.sin_family = AF_INET; addr.sin_port = htons(port_); addr.sin_addr.s_addr = INADDR_ANY;
        if (bind(server_fd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) return false;
        if (listen(server_fd_, LISTEN_BACKLOG) < 0) return false; return true;
    }

    void start(Handler handler) {
        running_.store(true);
        int cores = static_cast<int>(std::thread::hardware_concurrency());
        for (int i = 0; i < cores; ++i) workers_.emplace_back(&TcpGateSocket::gate_worker, this, handler);
    }

    bool send_encrypted(int fd, const uint8_t* data, size_t len) {
        auto enc = cipher_.encrypt(data, len);
        uint32_t enc_len = static_cast<uint32_t>(enc.size()); uint32_t be = htonl(enc_len);
        if (::send(fd, &be, sizeof(be), MSG_NOSIGNAL) < 0) return false; if (::send(fd, enc.data(), enc_len, MSG_NOSIGNAL) < 0) return false; return true;
    }

    void shutdown() { running_.store(false); for (auto& t : workers_) if (t.joinable()) t.join(); workers_.clear(); if (server_fd_ >= 0) { close(server_fd_); server_fd_ = -1; } }

private:
    uint16_t port_;
    AeadCipher cipher_;
    NonceStore nonce_store_;
    int server_fd_;
    std::atomic<bool> running_;
    std::vector<std::thread> workers_;

    void gate_worker(Handler handler) {
        int epfd = epoll_create1(EPOLL_CLOEXEC); if (epfd < 0) return;
        epoll_event ev{}; ev.events = EPOLLIN | EPOLLET; ev.data.fd = server_fd_;
        epoll_ctl(epfd, EPOLL_CTL_ADD, server_fd_, &ev);
        std::vector<epoll_event> events(EPOLL_BATCH);
        while (running_.load()) {
            int n = epoll_wait(epfd, events.data(), EPOLL_BATCH, 100);
            for (int i = 0; i < n; ++i) {
                int fd = events[i].data.fd;
                if (fd == server_fd_) accept_gate(epfd);
                else if (events[i].events & (EPOLLHUP | EPOLLERR)) { epoll_ctl(epfd, EPOLL_CTL_DEL, fd, nullptr); close(fd); }
                else process_gate(epfd, fd, handler);
            }
        }
        close(epfd);
    }

    void accept_gate(int epfd) {
        while (true) {
            int cfd = accept4(server_fd_, nullptr, nullptr, SOCK_NONBLOCK | SOCK_CLOEXEC);
            if (cfd < 0) break; tune_socket(cfd, true);
            epoll_event cev{}; cev.events = EPOLLIN | EPOLLET | EPOLLHUP | EPOLLERR; cev.data.fd = cfd; epoll_ctl(epfd, EPOLL_CTL_ADD, cfd, &cev);
        }
    }

    void process_gate(int epfd, int fd, Handler& handler) {
        uint32_t be = 0; if (recv_exact(fd, &be, sizeof(be)) < 0) { drop(epfd, fd); return; }
        uint32_t enc_len = ntohl(be);
        if (enc_len == 0 || enc_len > 131072) { drop(epfd, fd); return; }
        std::vector<uint8_t> enc(enc_len); if (recv_exact(fd, enc.data(), enc_len) < 0) { drop(epfd, fd); return; }
        auto plain = cipher_.decrypt(enc.data(), enc_len); if (plain.empty()) { drop(epfd, fd); return; }
        if (plain.size() < 8) { drop(epfd, fd); return; }
        int64_t ts = 0; std::memcpy(&ts, plain.data(), sizeof(ts));
        std::string nonce_key(reinterpret_cast<const char*>(enc.data()), AEAD_NONCE_LEN);
        if (!nonce_store_.check_and_store(nonce_key, ts)) { drop(epfd, fd); return; }
        handler(fd, plain);
    }

    void drop(int epfd, int fd) { epoll_ctl(epfd, EPOLL_CTL_DEL, fd, nullptr); close(fd); }

    ssize_t recv_exact(int fd, void* buf, size_t len) {
        size_t got = 0; char* ptr = static_cast<char*>(buf);
        while (got < len) { ssize_t r = recv(fd, ptr + got, len - got, 0); if (r <= 0) return -1; got += r; }
        return got;
    }
};

// ───────────────────────────────────────────────────────────────────
//  PRIORITY DISPATCHER
// ───────────────────────────────────────────────────────────────────

struct PrioritizedMessage { ConnPriority priority; int fd; std::string data; int64_t received_at_ms; };

class PriorityDispatcher {
public:
    using DispatchHandler = std::function<void(const PrioritizedMessage&)>;

    void enqueue(ConnPriority p, int fd, const std::string& data) {
        std::lock_guard<std::mutex> lk(lock_);
        queues_[static_cast<int>(p)].push_back({p, fd, data, now_ms()});
        cv_.notify_one();
    }

    void start(DispatchHandler handler, int num_threads = 1) {
        running_.store(true);
        for (int i = 0; i < num_threads; ++i) {
            workers_.emplace_back([this, handler]() {
                while (running_.load()) {
                    PrioritizedMessage msg;
                    {
                        std::unique_lock<std::mutex> lk(lock_);
                        cv_.wait_for(lk, std::chrono::milliseconds(50), [this]{ return has_work(); });
                        if (!pop_highest(msg)) continue;
                    }
                    handler(msg);
                }
            });
        }
    }

    void stop() { running_.store(false); cv_.notify_all(); for (auto& t : workers_) if (t.joinable()) t.join(); workers_.clear(); }

private:
    static constexpr int NUM_TIERS = 4;
    std::mutex lock_;
    std::condition_variable cv_;
    std::atomic<bool> running_{false};
    std::vector<PrioritizedMessage> queues_[NUM_TIERS];
    std::vector<std::thread> workers_;

    bool has_work() const { for (auto& q : queues_) if (!q.empty()) return true; return false; }

    bool pop_highest(PrioritizedMessage& out) {
        for (auto& q : queues_) {
            if (!q.empty()) { out = std::move(q.front()); q.erase(q.begin()); return true; }
        }
        return false;
    }

    static int64_t now_ms() { using namespace std::chrono; return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count(); }
};

inline ConnPriority priority_for(RoomID id) {
    switch (id) {
        case RoomID::ROOM0:    return ConnPriority::AUTHORITY;
        case RoomID::ROOM3:    return ConnPriority::EMERGENCY;
        case RoomID::EXTERNAL: return ConnPriority::GATE;
        default:               return ConnPriority::STANDARD;
    }
}

} // namespace mesh
