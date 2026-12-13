#include "mesh_transfer_token.hpp"
#include "mesh_kek.hpp"
#include <cassert>
#include <iostream>

int main() {
    uint8_t master[32]; for (int i = 0; i < 32; ++i) master[i] = static_cast<uint8_t>(i + 10);
    uint64_t epoch = static_cast<uint64_t>(time(nullptr) / 60);
    uint8_t decoy_kek[32];
    bool dk = mesh::derive_kek(master, sizeof(master), std::string("decoy"), epoch, decoy_kek, sizeof(decoy_kek));
    assert(dk);

    mesh::TransferToken t; t.from_room = 5; t.to_room = 0; t.amount_micro = 5000000; t.expiry_ts = time(nullptr) + 600; t.nonce = 123456;
    std::string hex; bool ok = mesh::sign_token_hex(t, decoy_kek, sizeof(decoy_kek), hex);
    assert(ok);

    mesh::TransferToken parsed;
    bool v = mesh::verify_token_hex(hex, decoy_kek, sizeof(decoy_kek), parsed);
    assert(v);
    std::cout << "Decoy transfer token test passed (verified with decoy KEK)\n";
    mesh::secure_zero(decoy_kek, sizeof(decoy_kek));
    return 0;
}
