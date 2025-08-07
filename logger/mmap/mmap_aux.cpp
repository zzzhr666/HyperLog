
#include "mmap_aux.h"

#include <cstring>

#include "utils/file_utils.h"

#include "utils/system_utils.h"

logger::MmapAux::MmapAux(logger::MmapAux::filepath file_path) : file_path_(std::move(file_path)), handle_(nullptr),
                                                                capacity_(0) {
    size_t actual_size = std::max(DEFAULT_CAPACITY, logger::fs::GetFileSize(file_path));
    Reserve_(actual_size);
    Init();
}

size_t logger::MmapAux::Size() const {
    if (IsValid()) {
        return Header_()->size;
    }
    return 0;
}

bool logger::MmapAux::Empty() const {
    return Size() == 0;
}

bool logger::MmapAux::IsValid() const {
    if (Header_() == nullptr) {
        return false;
    }
    return Header_()->magic_number == MmapAuxHeader::MAGIC_MMAP;
}

logger::MmapAux::MmapAuxHeader* logger::MmapAux::Header_() const {
    if (handle_ == nullptr || capacity_ < sizeof(MmapAuxHeader)) {
        return nullptr;
    }
    return static_cast<MmapAuxHeader*>(handle_);
}

void logger::MmapAux::Init() {
    MmapAuxHeader* header = Header_();
    if (header == nullptr) {
        return;
    }
    if (header->magic_number != MmapAuxHeader::MAGIC_MMAP) {
        header->magic_number = MmapAuxHeader::MAGIC_MMAP;
        header->size = 0;
    }
}

size_t logger::MmapAux::Capacity_() const noexcept {
    return capacity_;
}

uint8_t* logger::MmapAux::Data() const {
    if (IsValid()) {
        return static_cast<uint8_t*>(handle_) + sizeof(MmapAuxHeader);     //跳过头部
    }
    return nullptr;
}

size_t logger::MmapAux::GetValidCapacity_(size_t size) {
    size_t page_size = GetPageSize();
    return (size - 1 + page_size) / page_size * page_size;    //计算从出size个几节需要多少页面，再乘页面大小得到实际的空间
}

void logger::MmapAux::Reserve_(size_t new_size) {
    if (new_size <= capacity_) {
        return;
    }

    Unmap_();
    capacity_ = new_size;
    TryMap_(new_size);

}

void logger::MmapAux::Resize(size_t new_size) {
    if (IsValid()){
        EnsureCapacity_(new_size);
        Header_()->size = new_size;
    }
}

void logger::MmapAux::Clear() {
    if (IsValid()){
        Header_()->size = 0;
    }
}

void logger::MmapAux::EnsureCapacity_(size_t new_size) {
    size_t total_size = new_size + sizeof(MmapAuxHeader);
    if (total_size <= capacity_) {
        return;
    }

    auto current_size = capacity_;
    //若当前的容量不足，则按页增加，直到满足所需要求

    while (current_size < total_size) {
        current_size += GetPageSize();
    }

    Reserve_(current_size);

}

double logger::MmapAux::GetRatio() const {
    //获取已经写入的部分和剩余部分的比率
    if (IsValid()){
        return static_cast<double>(Size()) / (capacity_ - sizeof(MmapAuxHeader));
    }
    return 0;
}

void logger::MmapAux::Push(const void* data, size_t size) {
    if (IsValid()){
        size_t total_size = Size() + size;
        EnsureCapacity_(total_size);
        auto position = Data() + Size();
        std::memcpy(position,data,size);
        Header_()->size = total_size;
    }

}






