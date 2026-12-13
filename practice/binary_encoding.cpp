#include <stdint.h>
#include <stdio.h>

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

    printf("%llu\n", sign_conv_bug);
    printf("%llu\n", sign_conv);
    
    return 0;
}
