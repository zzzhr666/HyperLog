
#include "mmap_aux.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#include "defer.h"


bool logger::MmapAux::TryMap_(size_t capacity) {
    int fd = open(file_path_.c_str(), O_RDWR | O_CREAT, S_IRWXU);
    LOG_DEFER([&]() {
        if (fd != -1) {
            close(fd);
        }
    });
    if (fd == -1) {
        return false;
    } else {
        ftruncate(fd, capacity);
    }

    handle_ = mmap(nullptr, capacity, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    return handle_ != MAP_FAILED;
}

void logger::MmapAux::Unmap_() {
    if (handle_) {
        munmap(handle_, capacity_);
        handle_ = nullptr;
    }
}

void logger::MmapAux::Sync_() {
    //修改文件后调用该函数可以将其同步到磁盘
    if (handle_) {
        msync(handle_, capacity_, MS_SYNC);
    }
}

