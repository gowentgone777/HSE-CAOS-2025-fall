#pragma once

#include <cstdint>

typedef uint64_t u64;

struct JumpBuf {
    u64 rsp;
    u64 rip;

    u64 rbx;
    u64 rbp;
    u64 r12;
    u64 r13;
    u64 r14;
    u64 r15;
};

extern "C" [[gnu::returns_twice]] uint64_t SetJump(JumpBuf* buf);
extern "C" [[noreturn]] void LongJump(JumpBuf* buf, uint64_t value);
