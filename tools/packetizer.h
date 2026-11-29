#ifndef PACKETIZER_H
#define PACKETIZER_H

#include "Protocol.h"
#include "Reader.h"

typedef struct Packet {
    u8 *buffer;
    u64 size;
} Packet;
    
#endif
