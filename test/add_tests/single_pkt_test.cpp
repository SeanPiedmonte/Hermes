/*
* Single pkt add tests
*/

#include "Protocol.h"
#include "StockType.h"
#include "Parser.h"
#include "Reader.h"
#include "stdio.h"
#include "packetizer.h"
#include <gtest/gtest.h>

#define PKT_SIZE 1500

#ifdef __APPLE__
    #define FILENAME "/Users/seanpiedmonte/hermes/data/fixtures/category/add_order.itch"
#else
    #define FILENAME "~/hermes/data/fixtures/category/add_order.itch"
#endif

TEST(SINGLE_PKT_ADDS, SINGLE_PKT_ADD) {
    Result res = {Res,0,{0}};
    u8 buffer[PKT_SIZE], pkt_buf[PKT_SIZE];
    Message msg[103];

    FILE *src_file = fopen(FILENAME, "rb"); 
    ASSERT_NE(src_file, nullptr); 
    
    EXPECT_NE(read_to_memory_from_file(src_file, buffer, PKT_SIZE), 0);
    Packet pkt = packetize(buffer, PKT_SIZE, pkt_buf, PKT_SIZE);

    printf("PKT_SIZE: %lu\n", pkt.size);
    EXPECT_EQ(res.error = process_pkt(pkt.buffer, pkt.size, msg, 103).error, 0);
    printf("RESULT ERROR: %d\n", res.error);
}

/*int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}*/
