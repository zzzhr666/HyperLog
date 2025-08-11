#include <gtest/gtest.h>
#include "space.h"

using namespace logger;

class SpaceTest : public ::testing::Test {
protected:
    // 公共资源可放这里
};

TEST_F(SpaceTest, ConstructionAndCount) {
    Bytes b(1024);
    EXPECT_EQ(b.count(), 1024u);

    KiloBytes kb(2);
    EXPECT_EQ(kb.count(), 2u);

    Bits bit(16);
    EXPECT_EQ(bit.count(), 16u);
}

TEST_F(SpaceTest, ExplicitConversion) {
    KiloBytes kb(1);
    Bytes b = space_cast<Bytes>(kb);
    EXPECT_EQ(b.count(), 1024u);

    Bytes b2(2048);
    KiloBytes kb2 = space_cast<KiloBytes>(b2);
    EXPECT_EQ(kb2.count(), 2u);

    Bytes b3(16);
    Bits bit = space_cast<Bits>(b3);
    EXPECT_EQ(bit.count(), 16 * 8u);

    Bits bit2(32);
    Bytes b4 = space_cast<Bytes>(bit2);
    EXPECT_EQ(b4.count(), 4u);  // 32 bits = 4 bytes
}

TEST_F(SpaceTest, AdditionSameUnit) {
    Bytes b1(1024);
    Bytes b2(512);
    auto sum = b1 + b2;
    EXPECT_EQ(sum.count(), 1536u);
}

TEST_F(SpaceTest, AdditionDifferentUnits) {
    Bytes b1(1024);
    KiloBytes kb1(1);
    auto sum = b1 + kb1;  // 返回 Bytes 类型，单位更小
    EXPECT_EQ(sum.count(), 2048u);

    MegaBytes mb1(1);
    GigaBytes gb1(1);
    auto sum2 = mb1 + gb1;  // 返回 MegaBytes 类型
    EXPECT_EQ(sum2.count(), 1024u + 1u);
}

TEST_F(SpaceTest, SubtractionSameUnit) {
    Bytes b1(1024);
    Bytes b2(512);
    auto diff = b1 - b2;
    EXPECT_EQ(diff.count(), 512u);
}

TEST_F(SpaceTest, SubtractionDifferentUnits) {
    KiloBytes kb1(2);
    Bytes b1(1024);
    // 2 KB - 1 KB = 1 KB
    auto diff = kb1 - space_cast<KiloBytes>(b1);
    EXPECT_EQ(diff.count(), 1u);

    Bytes b2(3072);
    KiloBytes kb2(2);
    // 3 KB - 2 KB = 1 KB (注意先转为 Bytes)
    auto diff2 = space_cast<Bytes>(space_cast<KiloBytes>(b2)) - space_cast<Bytes>(kb2);
    EXPECT_EQ(diff2.count(), 1024u);
}

TEST_F(SpaceTest, CompoundAssignment) {
    Bytes b(100);
    b += Bytes(50);
    EXPECT_EQ(b.count(), 150u);

    b -= Bytes(25);
    EXPECT_EQ(b.count(), 125u);

    b *= 2;
    EXPECT_EQ(b.count(), 250u);

    b /= 5;
    EXPECT_EQ(b.count(), 50u);

    b %= 7;
    EXPECT_EQ(b.count(), 1u);
}

TEST_F(SpaceTest, IncrementDecrement) {
    Bytes b(10);
    ++b;
    EXPECT_EQ(b.count(), 11u);
    b++;
    EXPECT_EQ(b.count(), 12u);
    --b;
    EXPECT_EQ(b.count(), 11u);
    b--;
    EXPECT_EQ(b.count(), 10u);
}

TEST_F(SpaceTest, AssignmentBetweenUnits) {
    Bytes b(100);
    KiloBytes kb(1);

    b = kb;
    EXPECT_EQ(b.count(), 1024u);

    kb = space_cast<KiloBytes>(Bytes(2048));
    EXPECT_EQ(kb.count(), 2u);
}

TEST_F(SpaceTest, BitsAndBytesInteraction) {
    Bits bits(16);
    Bytes bytes = space_cast<Bytes>(bits);
    EXPECT_EQ(bytes.count(), 2u);

    Bytes b(3);
    Bits bits2 = space_cast<Bits>(b);
    EXPECT_EQ(bits2.count(), 24u);

    auto sum = bits + b;  // 单位更小是 Bits，自动转成 Bits
    EXPECT_EQ(sum.count(), 16u + 3u * 8u);
}

TEST_F(SpaceTest, ZeroAndEdgeCases) {
    Bytes zero(0);
    EXPECT_EQ(zero.count(), 0u);

    Bytes b(1);
    b -= Bytes(1);
    EXPECT_EQ(b.count(), 0u);

    Bytes b2(1);
    b2 %= 2;
    EXPECT_EQ(b2.count(), 1u);

    Bytes b3(10);
    b3 /= 3;
    EXPECT_EQ(b3.count(), 3u);  // 整数除法截断
}

TEST_F(SpaceTest, LargeValues) {
    constexpr size_t large = 10ULL * 1024 * 1024 * 1024; // 10 GB in bytes
    Bytes b(large);
    EXPECT_EQ(b.count(), large);

    GigaBytes gb(10);
    Bytes b2 = space_cast<Bytes>(gb);
    EXPECT_EQ(b2.count(), large);
}

TEST_F(SpaceTest, MixedUnitArithmeticPrecision) {
    // 1.5 KB + 500 Bytes = 2 KB (approx)
    KiloBytes kb(1);
    Bytes b(512);
    auto sum_bytes = space_cast<Bytes>(kb) + b;
    EXPECT_EQ(sum_bytes.count(), 1536u);

    auto sum_kb = space_cast<KiloBytes>(sum_bytes);
    EXPECT_EQ(sum_kb.count(), 1u);  // 截断为 1 KB

}

