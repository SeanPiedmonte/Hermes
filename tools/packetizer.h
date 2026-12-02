#ifndef PACKETIZER_H
#define PACKETIZER_H

#include "Protocol.h"
#include "Reader.h"
#include <string.h>

#define PKT_SIZE 1500

typedef struct Packet {
    u8 *buffer;
    u64 size;
} Packet;

Packet packetize(u8 *buffer, u64 size, u8 *pkt_buf, u64 pkt_size);
i32 shift_leftover(u8 *buffer, u64 size, u64 leftover);

#endif
