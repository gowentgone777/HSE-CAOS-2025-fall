#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <span>
#include <sys/mman.h>
#include <variant>

struct RingBuffer {
    using ElementType = int64_t;
    static constexpr size_t kPageSize = 1 << 12;

    static std::variant<RingBuffer, int> Create(size_t capacity) {
        if (capacity == 0) {
            return -1;
        }

        size_t all_page =
            (capacity * sizeof(ElementType) + kPageSize - 1) / kPageSize;
        size_t size = all_page * kPageSize;
        size_t real_capacity = size / sizeof(ElementType);
        void* data = mmap(nullptr, size * 2, PROT_READ | PROT_WRITE,
                          MAP_SHARED | MAP_ANON, -1, 0);

        if (data == MAP_FAILED) {
            return errno;
        }

        munmap(static_cast<uint8_t*>(data) + size, size);
        if (mremap(data, size, size,
                   MREMAP_MAYMOVE | MREMAP_FIXED | MREMAP_DONTUNMAP,
                   static_cast<uint8_t*>(data) + size) == MAP_FAILED) {
            munmap(data, size);
            return errno;
        }

        return {RingBuffer(static_cast<ElementType*>(data), real_capacity, 0, 0,
                           0)};
    }

    RingBuffer(const RingBuffer& other) = delete;
    RingBuffer& operator=(const RingBuffer& other) = delete;

    RingBuffer(RingBuffer&& other) noexcept
        : data_(other.data_), capacity_(other.capacity_), front_(other.front_),
          back_(other.back_), size_(other.size_) {
        other.capacity_ = 0;
        other.data_ = nullptr;
        other.size_ = 0;
    }

    size_t Capacity() const {
        return capacity_;
    }

    size_t Size() const {
        return size_;
    }

    bool Empty() const {
        return size_ == 0;
    }

    bool Full() const {
        return size_ == capacity_;
    }

    void PushBack(ElementType value) {
        if (Full()) {
            return;
        }

        data_[back_] = value;
        back_ = (back_ + 1) % capacity_;
        ++size_;
    }

    void PopBack() {
        if (Empty()) {
            return;
        }

        data_[(back_ - 1 + capacity_) % capacity_] = 0;

        back_ = (back_ - 1 + capacity_) % capacity_;
        --size_;
    }

    void PushFront(ElementType value) {
        if (Full()) {
            return;
        }

        front_ = (front_ - 1 + capacity_) % capacity_;
        data_[front_] = value;
        ++size_;
    }

    void PopFront() {
        if (Empty()) {
            return;
        }

        data_[front_] = 0;

        front_ = (front_ + 1) % capacity_;
        --size_;
    }

    std::span<ElementType> Data() {
        if (size_ == 0) {
            return std::span<ElementType>();
        }

        return std::span<ElementType>(data_ + front_, size_);
    }

    ElementType& operator[](size_t index) {
        if (index >= size_) {

            static ElementType dummy;
            return dummy;
        }
        return data_[(front_ + index) % capacity_];
    }

    ElementType operator[](size_t index) const {
        if (index >= size_) {
            return 0;
        }
        return data_[(front_ + index) % capacity_];
    }

    ElementType& Front() {
        if (Empty()) {
            static ElementType dummy;
            return dummy;
        }
        return data_[front_];
    }

    ElementType& Back() {
        if (Empty()) {
            static ElementType dummy;
            return dummy;
        }
        return data_[(back_ - 1 + capacity_) % capacity_];
    }

    ~RingBuffer() {
        munmap(data_, capacity_ * sizeof(ElementType) * 2);
    }

  private:
    RingBuffer(ElementType* data, size_t capacity, size_t front, size_t back,
               size_t size)
        : data_(data), capacity_(capacity), front_(front), back_(back),
          size_(size) {
    }

    ElementType* data_;
    size_t capacity_;
    size_t front_;
    size_t back_;
    size_t size_;
};
