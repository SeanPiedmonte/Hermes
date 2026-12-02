#include "packetizer.h"

Packet packetize(u8 *buffer, u64 size, u8 *pkt_buf, u64 pkt_size) {
    u64 offset = 0;
    u16 itch_size = 0;
    Packet pkt = {
        .buffer = pkt_buf,
        .size   = pkt_size
    };

    while (offset < pkt_size && offset < size) {
        itch_size = static_cast<u16>((buffer[offset] << 8)) | buffer[offset+1];
        pkt.buffer[offset] = buffer[offset];
        pkt.buffer[offset+1] = buffer[offset+1];
        if (itch_size+2 > (pkt_size - offset) || itch_size+2 > (size - offset)) {
            break;
        }

        offset+=2;
        memcpy(pkt.buffer+offset, buffer+offset, itch_size);
        offset+=itch_size;
    }

    pkt.size = offset;
    return pkt;
}

i32 shift_leftover(u8 *buffer, u64 size, u64 leftover) {
    i32 res = 0, i = 0; 
    u64 pos = size-leftover;
    while (pos < size) {
        buffer[i] = buffer[pos];
        pos++;
        i++;
    }
    return res;
}
