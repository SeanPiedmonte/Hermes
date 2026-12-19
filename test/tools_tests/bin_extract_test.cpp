#include "BigEndianConv.h"
#include <cstdint>
#include <gtest/gtest.h>
#include <stdint.h>

TEST(BE16_EXTRACT_TESTS, ZERO_CASE) {
    uint8_t buf[2] = {0x00, 0x00};

    EXPECT_EQ(be16_extract(buf[0], buf[1]), 0x0000);
}

TEST(BE16_EXTRACT_TESTS, SIMPLE_POS_VALUE_CASE) {
    uint8_t buf[2] = {0x12, 0x34};

    EXPECT_EQ(be16_extract(buf[0], buf[1]), 0x1234);
}

TEST(BE16_EXTRACT_TESTS, UINT16_MAX_CASE) {
    uint8_t buf[2] = {0xFF, 0xFF};

    EXPECT_EQ(be16_extract(buf[0], buf[1]), 0xFFFF);
}

TEST(BE16_EXTRACT_TESTS, MOST_SIGNIFICANT_BIT_SET) {
    uint8_t buf[2] = {0x80, 0x00};

    EXPECT_EQ(be16_extract(buf[0], buf[1]), 0x8000);
}

TEST(BE32_EXTRACT_TESTS, ZERO_CASE) {
    uint8_t buf[4] = {0x00, 0x00, 0x00, 0x00};

    EXPECT_EQ(be32_extract(buf), 0x00000000);
}

TEST(BE32_EXTRACT_TESTS, SIMPLE_POS_VALUE_CASE) {
    uint8_t buf[4] = {0x12, 0x34, 0x56, 0x78};

    EXPECT_EQ(be32_extract(buf), 0x12345678);
}

TEST(BE32_EXTRACT_TESTS, UINT32_MAX_CASE) {
    uint8_t buf[4] = {0xFF, 0xFF, 0xFF, 0xFF};

    EXPECT_EQ(be32_extract(buf), 0xFFFFFFFF);
}

TEST(BE32_EXTRACT_TESTS, MOST_SIGNIFICANT_BIT_SET) {
    uint8_t buf[4] = {0x80, 0x00, 0x00, 0x00};

    EXPECT_EQ(be32_extract(buf), 0x80000000);
}

TEST(BE32_EXTRACT_TESTS, TEST_0x80_2ND_BYTE) {
    uint8_t buf[4] = {0x00, 0x80, 0x00, 0x00};

    EXPECT_EQ(be32_extract(buf), 0x00800000);
}

TEST(BE32_EXTRACT_TESTS, TEST_0x80_3RD_BYTE) {
    uint8_t buf[4] = {0x00, 0x00, 0x80, 0x00};

    EXPECT_EQ(be32_extract(buf), 0x00008000);
}

TEST(BE32_EXTRACT_TESTS, TEST_0x80_4TH_BYTE) {
    uint8_t buf[4] = {0x00, 0x00, 0x00, 0x80};

    EXPECT_EQ(be32_extract(buf), 0x00000080);
}

/*int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}*/
