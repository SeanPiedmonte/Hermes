#include "packetizer.h"

Packet packetize(u8 *buffer, u64 size) {
    u8 pkt_buf[PKT_SIZE];
    u64 offset = 0;
    Packet pkt = {
        .buffer = pkt_buf,
        .size   = PKT_SIZE
    };
    

}
