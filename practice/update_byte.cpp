#include <stdint.h>

uint8_t get_byte(uint64_t v, uint32_t k) {
    unsigned char *u64 = (unsigned char *)(&v);
    
    if (k < 0 || k > 7) {
        return 0;
    }

    return u64[k];
}

void set_byte(uint64_t v, uint32_t k, uint8_t b) {
}
