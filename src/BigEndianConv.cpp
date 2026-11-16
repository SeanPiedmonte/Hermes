#include "BigEndianConv.h"
#include <stdio.h>

u16 be16_conv(u8 msb, u8 lsb) {
    return static_cast<u16>((lsb << 8) | msb);
}

u32 be32_conv(u8 buf[4]) {
    return static_cast<u32>((buf[3] << 24) | (buf[2] << 16) | (buf[1] << 8) |
                            buf[0]);
}

u64 be48_conv(u8 buf[6]) {
    return (static_cast<u64>(buf[5]) << 40) | (static_cast<u64>(buf[4]) << 32) 
            | static_cast<u64>((buf[3] << 24) | (buf[2] << 16) | (buf[1] << 8) 
            | buf[0]);
}

u64 be64_conv(u8 buf[8]) {
    return (static_cast<u64>(buf[7]) << 56) | (static_cast<u64>(buf[6]) << 48) |
           (static_cast<u64>(buf[5]) << 40) | (static_cast<u64>(buf[4]) << 32) | 
           static_cast<u64>((buf[3] << 24) | (buf[2] << 16)  | (buf[1] << 8) 
           | buf[0]);
}

u16 be16_extract(u8 msb, u8 lsb) {
    return static_cast<u16>((msb << 8) | lsb);
}

u32 be32_extract(u8 buf[4]) {
    return static_cast<u32>((buf[0] << 24) | (buf[1] << 16) | (buf[2] << 8) |
                            buf[3]);
}

u64 be48_extract(u8 buf[6]) {
    printf("%02x %02x %02x %02x %02x %02x\n", buf[0], buf[1], buf[2], buf[3], buf[4], buf[5]);
    printf("%llu %llu %llu %u %u %u\n", static_cast<u64>(buf[0]) << 40, static_cast<u64>(buf[1]) << 32,
        static_cast<u64>(buf[2] << 24), buf[3] << 16, buf[4] << 8, buf[5]);
    printf("%llu\n", (u64(buf[0]) << 40) | (u64(buf[1]) << 32) 
            | (u64(buf[2]) << 24) | (u64(buf[3]) << 16) | (u64(buf[4]) << 8) 
            | u64(buf[5]));
    return (u64(buf[0]) << 40) | (u64(buf[1]) << 32) 
            | (u64(buf[2]) << 24) | (u64(buf[3]) << 16) | (u64(buf[4]) << 8) 
            | u64(buf[5]);
}

u64 be64_extract(u8 buf[8]) {
    return (static_cast<u64>(buf[0]) << 56) | (static_cast<u64>(buf[1]) << 48) |
           (static_cast<u64>(buf[2]) << 40) | (static_cast<u64>(buf[3]) << 32) | 
           static_cast<u64>((buf[4] << 24) | (buf[5] << 16)  | (buf[6] << 8) 
           | buf[7]);
}
