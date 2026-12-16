/*
* Single pkt add tests
*/

#include "StockType.h"
#include "Parser.h"
#include "Reader.h"
#include "stdio.h"
#include "packetizer.h"
#include <gtest/gtest.h>

#define PKT_SIZE 1500
#define FILENAME "/Users/seanpiedmonte/hermes/data/fixtures/category/add_order.itch"

TEST(SINGLE_PKT_ADDS, SINGLE_PKT_ADD) {
    Result res = {Res,0,{0}};
    u8 buffer[PKT_SIZE], pkt_buf[PKT_SIZE];
    Message msg[103];

    FILE *src_file = fopen(FILENAME, "rb"); 
    EXPECT_NE(src_file, nullptr); 

    Packet pkt = packetize(buffer, PKT_SIZE, pkt_buf, PKT_SIZE);
    EXPECT_EQ(process_pkt(pkt.buffer, pkt.size, msg, 103).error, res.error);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
