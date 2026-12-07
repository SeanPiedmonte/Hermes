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
  unsigned char *u32 = (unsigned char *)(&v);

  for (i=0; i < 4; i++) { 
    printf("%02x ", u32[i]);
  }
  printf("\n");

  return u32;
}

unsigned char *show_bytes_ui64(uint64_t v) {
  int i;
  unsigned char *u64 = (unsigned char *)(&v);

  for (i=0; i < 8; i++) { 
    printf("%02x ", u64[i]);
  }
  printf("\n");

  return u64;
}

unsigned char *show_bytes_f64(double v) {
  int i;
  unsigned char *f64 = (unsigned char *)(&v);

  for (i=0; i < 8; i++) { 
    printf("%02x ", f64[i]);
  }
  printf("\n");

  return f64;
}

int main(void) {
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

    printf("RES UI32: ");
    show_bytes_ui32(x);
    printf("\n");

    printf("RES UI64: ");
    show_bytes_ui64(y);
    printf("\n");

    printf("RES F64: ");
    show_bytes_f64(z);
    printf("\n");
}
