#pragma once

#include <filesystem>

namespace logger {
    static constexpr size_t DEFAULT_CAPACITY = 512 * 1024; //默认大小为512KB
    class MmapAux {
    public:
        using filepath = std::filesystem::path;

        explicit MmapAux(filepath file_path);

        ~MmapAux() = default;

        MmapAux(MmapAux const&) = delete;

        MmapAux& operator=(MmapAux const&) = delete;

        void Resize(size_t new_size);

        [[nodiscard]] uint8_t* Data() const;

        [[nodiscard]] size_t Size() const;

        void Clear();

        void Push(const void* data, size_t size);

        [[nodiscard]] double GetRatio() const;

        [[nodiscard]] bool Empty() const;

    private:
        void Reserve_(size_t new_size);

        void EnsureCapacity_(size_t new_size);

        [[nodiscard]] size_t Capacity_() const noexcept;

        static size_t GetValidCapacity_(size_t size);

        bool TryMap_(size_t capacity);

        void Unmap_();

        void Sync_();

        [[nodiscard]] bool IsValid() const;

        void Init();

    private:
        struct MmapAuxHeader {
            static constexpr uint32_t MAGIC_MMAP = 0x50414D4D;      //50->P 41->A  4D->M
            uint32_t magic_number = MAGIC_MMAP;
            size_t size;
        };

        [[nodiscard]] MmapAuxHeader* Header_() const;


    private:


        filepath file_path_;
        void* handle_;
        size_t capacity_;
    };

}



