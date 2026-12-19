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

TEST(BE48_EXTRACT_TESTS, TEST_ZERO_BYTES) {
    uint8_t buf[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

    EXPECT_EQ(be48_extract(buf), 0x0000000000000000);
}

TEST(BE48_EXTRACT_TESTS, TEST_U48_MAX) {
    uint8_t buf[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00};

    EXPECT_EQ(be48_extract(buf), 0x0000FFFFFFFFFFFF);
}

TEST(BE48_EXTRACT_TESTS, TEST_SIMPLE_VALUE_CASE) {
    uint8_t buf[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x00, 0x00};

    EXPECT_EQ(be48_extract(buf), 0x0000010203040506);
}

TEST(BE48_EXTRACT_TESTS, HIGH_BIT_SET_CASE) {
    uint8_t buf[8] = {0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x00, 0x00};

    EXPECT_EQ(be48_extract(buf), 0x0000808080808080);
}

TEST(BE48_EXTRACT_TESTS, TIMESTAMP_NS_CASE) {
    uint8_t buf[8] = {0x4E, 0x94, 0x91, 0x4F, 0x00, 0x00, 0x00, 0x00};

    EXPECT_EQ(be48_extract(buf), 0x00004E94914F0000);
}

TEST(BE64_EXTRACT_TESTS, TEST_ZERO_BYTES) {
    uint8_t buf[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

    EXPECT_EQ(be64_extract(buf), 0x0000000000000000);
}

TEST(BE64_EXTRACT_TESTS, TEST_U64_MAX) {
    uint8_t buf[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

    EXPECT_EQ(be64_extract(buf), 0xFFFFFFFFFFFFFFFF);
}

TEST(BE64_EXTRACT_TESTS, TEST_SIMPLE_VALUE_CASE) {
    uint8_t buf[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};

    EXPECT_EQ(be64_extract(buf), 0x0102030405060708);
}

TEST(BE64_EXTRACT_TESTS, HIGH_BIT_SET_CASE) {
    uint8_t buf[8] = {0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80};

    EXPECT_EQ(be64_extract(buf), 0x8080808080808080);
}
