#include "packetizer.h"

Packet packetize(u8 *buffer, u64 size) {
    u8 pkt_buf[PKT_SIZE];
    u64 offset = 0;
    u16 itch_size = 0;
    Packet pkt = {
        .buffer = pkt_buf,
        .size   = PKT_SIZE
    };

    while (offset < PKT_SIZE && offset < size) {
        itch_size = static_cast<u16>((buffer[offset] << 8)) | buffer[offset+1];
        pkt.buffer[offset] = buffer[offset];
        pkt.buffer[offset+1] = buffer[offset+1];
        if (itch_size > (PKT_SIZE - offset) || itch_size > (size - offset)) {
            break;
        }

        offset+=2;
        memcpy(pkt.buffer+offset, buffer+offset, itch_size);
        offset+=itch_size;
    }

    pkt.size = offset;
    return pkt;
}
