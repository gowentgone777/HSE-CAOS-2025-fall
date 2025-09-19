#pragma once

#include <cerrno>
#include <cstddef>
#include <cstring>
#include <string_view>
#include <unistd.h>

struct BufWriter {
    BufWriter(int fd, size_t buf_capacity)
        : fd_(fd), buf_capacity_(buf_capacity), buf_size_(0) {
        buf_ = new char[buf_capacity_];
    }

    // Non-copyable
    BufWriter(const BufWriter&) = delete;
    BufWriter& operator=(const BufWriter&) = delete;

    // Non-movable
    BufWriter(BufWriter&&) = delete;
    BufWriter& operator=(BufWriter&&) = delete;

    int Write(std::string_view data) {

        size_t written = 0;

        while (written < data.size()) {
            size_t available =
                std::min(buf_capacity_ - buf_size_, data.size() - written);
            for (size_t i = 0; i < available; i++) {
                buf_[buf_size_++] = data[written++];
            }
            if (buf_size_ == buf_capacity_) {
                int flush_ret = Flush();
                if (flush_ret != 0) {
                    return flush_ret;
                }
            }
        }
        return 0;
    }

    int Flush() {
        size_t written = 0;
        while (written < buf_size_) {
            ssize_t wret = write(fd_, buf_ + written, buf_size_ - written);
            if (wret < 0) {
                return -errno;
            }
            written += wret;
        }
        buf_size_ = 0;

        return 0;
    }

    ~BufWriter() {
        Flush();
        delete[] buf_;
    }

  private:
    int fd_;
    size_t buf_capacity_;
    size_t buf_size_;
    char* buf_;
};
