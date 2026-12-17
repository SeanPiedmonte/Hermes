#include <cstdint>
#include <stdio.h>
#include <stdint.h>

int main(void) {
    printf("STATIC_CAST -1 TEST: %u\n", static_cast<uint32_t>(-1));
    printf("-1 < 0u: %d\n", -1 < 0u);
    printf("uint8_t(200 + 100) TEST: %u\n", uint8_t(200 + 100));
    printf("UINT32_MAX to INT32: %d\n", int32_t(UINT32_MAX));
}
