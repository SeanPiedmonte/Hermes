#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <bit>

void print_base(uint64_t v) {
  uint64_t val = v;
  int i;
  const unsigned char hex_digits[17] = "0123456789ABCDEF";
  printf("DECIMAL: %llu\n", v);

  /* Print Hex */
  printf("0x");
  for (i=15; i >= 0; i--) {
    printf("%c", hex_digits[(val >> (i*4)) & 0xF]);
  }
  printf("\n");

  /* Print Binary */
  for (i=63; i >= 0; i--) {
    (val >> i) & 0x1 ? printf("1") : printf("0");
  } 
  printf("\n");

}

unsigned char *show_bytes_ui32(uint32_t v) {
  int i;
  const unsigned char hex_digits[17] = "0123456789ABCDEF";
  unsigned char *u32 = (unsigned char *)malloc(9);

  for (i=7; i >= 0; i--) { 
    u32[i] = hex_digits[(v >> (i*4)) & 0xF];
  }
  u32[8] = '\0';

  return u32;
}

unsigned char *show_bytes_ui64(uint64_t v) {
  int i;
  const unsigned char hex_digits[17] = "0123456789ABCDEF";
  unsigned char *u32 = (unsigned char *)malloc(17);

  for (i=15; i >= 0; i--) { 
    u32[i] = hex_digits[(v >> (i*4)) & 0xF];
  }
  u32[16] = '\0';

  return u32;
}

unsigned char *show_bytes_f64(double v) {
  int i;
  uint64_t d_val = (uint64_t)v;
  const unsigned char hex_digits[17] = "0123456789ABCDEF";
  unsigned char *u32 = (unsigned char *)malloc(17);

  for (i=15; i >= 0; i--) { 
    u32[i] = hex_digits[((long)v >> (i*4)) & 0xF];
  }
  u32[16] = '\0';

  return u32;
}

int main(void) {
    unsigned char *res;
    uint32_t x = 0x12345678;
    uint64_t y = 0x1234567890123456;
    double   z = 155.0;

    if (std::endian::native == std::endian::little) {
        printf("CPU is Little Endian\n");
    } else if (std::endian::native == std::endian::big) {
        printf("CPU is Big Endian\n");
    } else {
        printf("CPU is Mixed Endian\n");
    }

    res = show_bytes_ui32(x);
    printf("RES UI32: %s\n", res);

    res = show_bytes_ui64(y);
    printf("RES UI64: %s\n", res);

    res = show_bytes_f64(z);
    printf("RES F64: %s\n", res);
}
