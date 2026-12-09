#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "mesh_kek.hpp"
#include "mesh_transfer_token.hpp"

using namespace mesh;

static const char* AUDIT_PATH = "audit/decoy_events.log";

static void ensure_audit_dir() {
    struct stat st; if (stat("audit", &st) != 0) mkdir("audit", 0700);
}

// Very small demo CLI: verify a hex token using decoy KEK derived from master provided as env
int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: decoy_adapter <master_hex> <token_hex>\n";
        return 2;
    }
    // master_hex -> raw
    std::string master_hex = argv[1];
    std::string token_hex = argv[2];
    if (master_hex.size() != 64) { std::cerr << "master must be 32 bytes hex\n"; return 2; }
    uint8_t master[32];
    for (size_t i = 0; i < 32; ++i) {
        auto hi = master_hex[i*2]; auto lo = master_hex[i*2+1];
        auto val = (uint8_t)((std::isdigit(hi) ? hi-'0' : hi-'a'+10) << 4) | (uint8_t)(std::isdigit(lo) ? lo-'0' : lo-'a'+10);
        master[i] = val;
    }

    uint8_t decoy_kek[32];
    uint64_t epoch = static_cast<uint64_t>(time(nullptr) / 60); // minute epoch
    if (!derive_kek(master, sizeof(master), std::string("decoy"), epoch, decoy_kek, sizeof(decoy_kek))) {
        std::cerr << "derive_kek failed\n"; return 2;
    }

    TransferToken t;
    bool ok = verify_token_hex(token_hex, decoy_kek, sizeof(decoy_kek), t);
    ensure_audit_dir();
    std::ofstream audit(AUDIT_PATH, std::ios::app);
    if (ok) {
        audit << "DEC0Y_DETECTED time=" << time(nullptr) << " from=" << t.from_room << " to=" << t.to_room << " amount=" << t.amount_micro << " nonce=" << t.nonce << "\n";
        audit.close();
        std::cout << "Decoy token verified: event logged, entering HYPER defensive flow\n";
        return 0;
    } else {
        audit << "DEC0Y_REJECT time=" << time(nullptr) << " token_invalid\n";
        audit.close();
        std::cout << "Token not signed by decoy KEK\n";
        return 1;
    }
}
