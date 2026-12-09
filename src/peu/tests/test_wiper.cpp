#include <cstdio>
#include <cstdint>
#include <cstddef>
#include "ram_wiper.hpp"

int main() {
    // Test SecureBuffer auto-wipe
    {
        mesh::SecureBuffer<32> key;
        for (int i = 0; i < 32; i++) key.data()[i] = 0xAB;
        printf("Key[0] before scope end: 0x%02X\n", key.data()[0]);
    }
    printf("SecureBuffer destroyed cleanly\n");

    // Test standalone deep_wipe
    uint8_t buf[16];
    for (int i = 0; i < 16; i++) buf[i] = 0xDE;
    mesh::RAMWiper::deep_wipe(buf, 16);
    printf("buf[0] after deep_wipe: 0x%02X\n", buf[0]);

    return 0;
}
