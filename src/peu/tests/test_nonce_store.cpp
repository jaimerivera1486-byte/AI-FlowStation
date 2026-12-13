#include "mesh_socket.hpp"
#include <cassert>
#include <iostream>

int main() {
    mesh::NonceStore ns;
    int64_t ts = 1000;
    std::string n1 = std::string("nonce1");
    // fresh
    assert(ns.check_and_store(n1, ts) == true);
    // replay
    assert(ns.check_and_store(n1, ts) == false);

    // fill up to cap
    for (size_t i = 0; i < mesh::NONCE_CACHE_MAX + 10; ++i) {
        std::string s = "n" + std::to_string(i);
        ns.check_and_store(s, ts + (int)i);
    }
    // the very first nonce should have been pruned and thus accepted again
    assert(ns.check_and_store(n1, ts + 200000) == true);

    std::cout << "NonceStore unit test passed" << std::endl;
    return 0;
}
