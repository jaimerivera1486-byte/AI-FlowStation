#include "mesh_transfer_token.hpp"
#include "mesh_kek.hpp"
#include <cassert>
#include <iostream>

int main() {
    // master test key (32 random bytes)
    uint8_t master[32];
    for (int i = 0; i < 32; ++i) master[i] = static_cast<uint8_t>(i + 1);
    uint64_t epoch = 12345;
    uint8_t transfer_kek[32];
    bool dk = mesh::derive_kek(master, sizeof(master), std::string("transfer_kek"), epoch, transfer_kek, sizeof(transfer_kek));
    assert(dk);

    mesh::TransferToken t;
    t.from_room = 1; t.to_room = 0; t.amount_micro = 1000000; t.expiry_ts = time(nullptr) + 3600; t.nonce = 42;
    std::string hex;
    bool ok = mesh::sign_token_hex(t, transfer_kek, sizeof(transfer_kek), hex);
    assert(ok);

    mesh::TransferToken parsed;
    bool v = mesh::verify_token_hex(hex, transfer_kek, sizeof(transfer_kek), parsed);
    assert(v);
    assert(parsed.from_room == t.from_room);
    assert(parsed.to_room == t.to_room);
    assert(parsed.amount_micro == t.amount_micro);
    std::cout << "TransferToken sign/verify test passed\n";
    mesh::secure_zero(transfer_kek, sizeof(transfer_kek));
    return 0;
}
