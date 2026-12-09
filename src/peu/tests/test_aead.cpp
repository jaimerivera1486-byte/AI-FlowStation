#include "mesh_socket.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    uint8_t key[mesh::AEAD_KEY_LEN];
    RAND_bytes(key, mesh::AEAD_KEY_LEN);
    mesh::AeadCipher c(key, mesh::AEAD_KEY_LEN);

    std::string msg = "hello world";
    auto enc = c.encrypt(reinterpret_cast<const uint8_t*>(msg.data()), msg.size());
    auto dec = c.decrypt(enc.data(), enc.size());
    assert(!dec.empty());
    std::string out(reinterpret_cast<const char*>(dec.data()), dec.size());
    assert(out == msg);

    // Tamper with ciphertext (flip a byte)
    enc[10] ^= 0xFF;
    auto dec2 = c.decrypt(enc.data(), enc.size());
    assert(dec2.empty());

    std::cout << "AEAD unit test passed" << std::endl;
    return 0;
}
