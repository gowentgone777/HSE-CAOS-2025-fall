#include <stack.hpp>

#include <cassert>
#include <sys/mman.h>

constexpr size_t kPageSize = 4096;

Stack Stack::Allocate(size_t pages) {
    size_t len = (pages + 1) * kPageSize;
    void* ptr = mmap(0, len, PROT_READ | PROT_WRITE,
                     MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    mprotect(ptr, kPageSize, PROT_NONE);
    return Stack(ptr, len);
}

Stack::~Stack() {
    if (!IsEmpty()) {
        munmap(ptr_, len_);
    }
}
