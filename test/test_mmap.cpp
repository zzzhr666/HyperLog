#include <gtest/gtest.h>
#include <cstring>
#include <cstdio>
#include <fstream>
#include "logger/mmap/mmap_aux.h"

using namespace logger;
using namespace std::filesystem;

class MmapAuxTest : public ::testing::Test {
protected:
    path temp_file = std::filesystem::temp_directory_path() / "test_mmap_aux.tmp";

    MmapAux* mmap_aux = nullptr;

    void SetUp() override {
        // 创建或清空测试文件，并预分配默认大小
        {
            std::ofstream ofs(temp_file, std::ios::binary | std::ios::trunc);
            if (!ofs) {
                throw std::runtime_error("Failed to create temp file for mmap test");
            }
            // 写入至少 DEFAULT_CAPACITY 字节
            constexpr size_t default_capacity = 4096;
            ofs.seekp(default_capacity - 1);
            ofs.write("", 1);
        }
        mmap_aux = new MmapAux(temp_file);
    }

    void TearDown() override {
        delete mmap_aux;
        std::remove(temp_file.string().c_str());
    }
};

TEST_F(MmapAuxTest, ResizeAndDataValid) {
    mmap_aux->Resize(1024 * 1024);  // 1MB
    uint8_t* data = mmap_aux->Data();
    EXPECT_NE(data, nullptr);
    EXPECT_EQ(mmap_aux->Size(), 1024 * 1024);
    EXPECT_FALSE(mmap_aux->Empty());
}

TEST_F(MmapAuxTest, PushAndSize) {
    mmap_aux->Clear();  // 清空已有数据，size = 0

    const char test_data1[] = "hello mmap";
    mmap_aux->Push(test_data1, sizeof(test_data1));
    EXPECT_EQ(mmap_aux->Size(), sizeof(test_data1));

    const char test_data2[] = " again";
    mmap_aux->Push(test_data2, sizeof(test_data2));
    EXPECT_EQ(mmap_aux->Size(), sizeof(test_data1) + sizeof(test_data2));

    uint8_t* data_ptr = mmap_aux->Data();
    ASSERT_NE(data_ptr, nullptr);  // 确认指针有效

    // 验证追加的数据内容是否正确
    EXPECT_EQ(std::memcmp(data_ptr, test_data1, sizeof(test_data1)), 0);
    EXPECT_EQ(std::memcmp(data_ptr + sizeof(test_data1), test_data2, sizeof(test_data2)), 0);
}



TEST_F(MmapAuxTest, ClearAndEmpty) {
    mmap_aux->Resize(512);
    const char test_data[] = "data";
    mmap_aux->Push(test_data, sizeof(test_data));
    EXPECT_FALSE(mmap_aux->Empty());
    mmap_aux->Clear();
    EXPECT_TRUE(mmap_aux->Empty());
    EXPECT_EQ(mmap_aux->Size(), 0);
}

TEST_F(MmapAuxTest, GetRatioCheck) {
    mmap_aux->Resize(1024);
    double ratio = mmap_aux->GetRatio();
    EXPECT_GE(ratio, 0.0);
    EXPECT_LE(ratio, 1.0);
}

TEST_F(MmapAuxTest, ResizeTwice) {
    mmap_aux->Resize(512);
    EXPECT_NE(mmap_aux->Data(), nullptr);
    mmap_aux->Resize(2048);
    EXPECT_NE(mmap_aux->Data(), nullptr);
}

TEST_F(MmapAuxTest, InvalidFileResizeFails) {
    MmapAux bad_mmap("/invalid/path/xxx");
    bad_mmap.Resize(1024);

    EXPECT_EQ(bad_mmap.Size(), 0);
    EXPECT_EQ(bad_mmap.Data(), nullptr);
}
// 边界大小测试，极小和极大
TEST_F(MmapAuxTest, BoundarySizeTest) {
    mmap_aux->Resize(1);
    EXPECT_EQ(mmap_aux->Size(), 1);
    EXPECT_NE(mmap_aux->Data(), nullptr);

    mmap_aux->Clear();

    // 尝试较大尺寸，假设4MB
    constexpr size_t large_size = 4 * 1024 * 1024;
    mmap_aux->Resize(large_size);
    EXPECT_EQ(mmap_aux->Size(), large_size);
    EXPECT_NE(mmap_aux->Data(), nullptr);
}

// 多次 Clear 和 Push 交替写入
TEST_F(MmapAuxTest, MultipleClearAndPush) {
    const char data1[] = "abc";
    const char data2[] = "1234567890";

    for (int i = 0; i < 5; ++i) {
        mmap_aux->Clear();
        EXPECT_TRUE(mmap_aux->Empty());
        mmap_aux->Push(data1, sizeof(data1));
        EXPECT_EQ(mmap_aux->Size(), sizeof(data1));

        mmap_aux->Push(data2, sizeof(data2));
        EXPECT_EQ(mmap_aux->Size(), sizeof(data1) + sizeof(data2));
    }
}

// 跨页边界写入（假设页面大小4096字节）
TEST_F(MmapAuxTest, CrossPageBoundaryPush) {
    constexpr size_t page_size = 4096; // 需要根据实际GetPageSize调整
    mmap_aux->Clear();

    std::vector<uint8_t> big_data(page_size + 100, 0xAA); // 超过一页
    mmap_aux->Push(big_data.data(), big_data.size());

    EXPECT_EQ(mmap_aux->Size(), big_data.size());
    uint8_t* data_ptr = mmap_aux->Data();
    ASSERT_NE(data_ptr, nullptr);
    EXPECT_EQ(std::memcmp(data_ptr, big_data.data(), big_data.size()), 0);
}

// 连续大量Push自动扩容测试
TEST_F(MmapAuxTest, MultiplePushAutoResize) {
    mmap_aux->Clear();
    constexpr int times = 1000;
    const char small_data[] = "x";

    for (int i = 0; i < times; ++i) {
        mmap_aux->Push(small_data, sizeof(small_data));
        EXPECT_NE(mmap_aux->Data(), nullptr);
    }
    EXPECT_EQ(mmap_aux->Size(), times * sizeof(small_data));
}

// 数据覆盖测试（先写入再修改）
TEST_F(MmapAuxTest, DataOverwriteTest) {
    mmap_aux->Clear();

    const char original[] = "original_data";
    mmap_aux->Push(original, sizeof(original));

    uint8_t* data_ptr = mmap_aux->Data();
    ASSERT_NE(data_ptr, nullptr);

    // 直接修改映射内存内容
    const char new_data[] = "overwrite";
    std::memcpy(data_ptr + 0, new_data, sizeof(new_data));

    // Size 不变，检查覆盖结果
    EXPECT_EQ(mmap_aux->Size(), sizeof(original));
    EXPECT_EQ(std::memcmp(data_ptr, new_data, sizeof(new_data)), 0);
}





