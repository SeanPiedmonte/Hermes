#include <stdint.h>
#include <stdio.h>

uint8_t get_byte(uint64_t v, uint32_t k) {
    unsigned char *u64 = (unsigned char *)(&v);
    
    if (k < 0 || k > 7) {
        return 0;
    }

    return u64[k];
}

void set_byte(uint64_t *v, uint32_t k, uint8_t b) {
    unsigned char *u64 = (unsigned char *)(v);

    if (k < 0 || k > 7) {
        return;
    }

    u64[k] = b;

    v = (uint64_t *)u64;
}

int main(void) {
    uint64_t values = 0x0000000000000000;
    
    set_byte(&values, 0, 0x12);
    set_byte(&values, 1, 0x34);
    set_byte(&values, 2, 0x56);
    set_byte(&values, 3, 0x78);
    set_byte(&values, 4, 0x90);
    set_byte(&values, 5, 0x78);
    set_byte(&values, 6, 0x56);
    set_byte(&values, 7, 0x34);

    uint8_t val = get_byte(values, 0);
    printf("%02x\n", val);
    val = get_byte(values, 1);
    printf("%02x\n", val);
    val = get_byte(values, 2);
    printf("%02x\n", val);
    val = get_byte(values, 3);
    printf("%02x\n", val);
    val = get_byte(values, 4);
    printf("%02x\n", val);
    val = get_byte(values, 5);
    printf("%02x\n", val);
    val = get_byte(values, 6);
    printf("%02x\n", val);
    val = get_byte(values, 7);
    printf("%02x\n", val);
}
