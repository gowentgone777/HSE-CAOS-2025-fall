#include "simple-allocator.hpp"

#include <sys/mman.h>
#include <syscalls.hpp>

#include <cstddef>
#include <type_traits>

struct AllocatorState {
    static constexpr size_t kBlockSize = 16;
    static constexpr size_t kPageSize = 1 << 12;
    void *head, *tmp;
    size_t tmp_page;

    void* Allocate16() {
        if (head != nullptr) {
            void* block = head;
            head = *reinterpret_cast<void**>(head);
            return block;
        }
        if (tmp_page >= kBlockSize) {
            void* block = tmp;
            tmp = reinterpret_cast<int8_t*>(tmp) + kBlockSize;
            tmp_page -= kBlockSize;

            return block;
        }
        void* page = MMap(NULL, kPageSize, PROT_READ | PROT_WRITE,
                          MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (page == MAP_FAILED) {
            return nullptr;
        }
        tmp = reinterpret_cast<int8_t*>(page);
        tmp_page = kPageSize - kBlockSize;
        void* block = tmp;
        tmp = reinterpret_cast<char*>(tmp) + kBlockSize;

        return block;
    }

    void Deallocate(void* ptr) {
        if (ptr == nullptr) {
            return;
        }

        *reinterpret_cast<void**>(ptr) = head;
        head = ptr;
    }
};

static AllocatorState allocator_state_;
static_assert(std::is_trivially_constructible_v<AllocatorState>);

void* Allocate16() {
    return allocator_state_.Allocate16();
}

void Deallocate16(void* ptr) {
    allocator_state_.Deallocate(ptr);
}
