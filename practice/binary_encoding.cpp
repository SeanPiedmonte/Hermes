#include <stdint.h>
#include <stdio.h>

static int g_failures = 0;

#define CHECK_EQ_HEX(actual, expected, label)                                                                     \
    do {                                                                                                          \
        uint64_t a_ = (uint64_t)(actual);                                                                           \
        uint64_t e_ = (uint64_t)(expected);                                                                         \
        if (a_ == e_) {                                                                                           \
            printf("PASS  %-24s 0x%016llx\n", (label), a_);                                                       \
        } else {                                                                                                  \
            printf("FAIL  %-24s got 0x%016llx want 0x%016llx  (%s):(%d)\n", (label), a_, e_, __FILE__, __LINE__); \
            g_failures++;                                                                                         \
        }                                                                                                         \
    } while(0)                                                                                                    

uint64_t read_be32_bug(unsigned char *buffer) {
    return (buffer[0] << 24) | (buffer[1] << 16) | (buffer[2] << 8) | buffer[3];
}

uint64_t read_be32(unsigned char *buffer) {
    return ((uint64_t)buffer[0] << 24) | ((uint64_t)buffer[1] << 16) | 
            ((uint64_t)buffer[2] << 8) | (uint64_t)buffer[3];
}

int main(void) {
    unsigned char buffer[4] = { 0x80, 0x00, 0x00, 0x00 };
    uint64_t sign_conv_bug = read_be32_bug(buffer);
    uint64_t sign_conv = read_be32(buffer);
    
    // Remove comment to enable to bugged case
    //CHECK_EQ_HEX(sign_conv_bug, 0x80000000u, "bug: 0x80 00 00 00");
    CHECK_EQ_HEX(sign_conv, 0x80000000u, "fixed: 0x80 00 00 00");

    if (g_failures) {
        printf("TESTS FAILED: %d\n", g_failures);
        return 1;
    }

    return 0;
}
