#include "mul8.hpp"

#include <cstdint>

void SatMul8(float* f) {

    unsigned int value = *reinterpret_cast<unsigned int*>(f);
    unsigned int sign = value & 0x80000000;
    unsigned int exp = (value >> 23) & 0xFF;
    unsigned int mnt = value & 0x007FFFFF;
    //
    if (exp == 0xFF || (exp == 0 && mnt == 0)) {
        return;
    }

    if (exp == 0) {
        mnt = mnt << 3;
        if (mnt <= 0x007FFFFF) {
            *reinterpret_cast<unsigned int*>(f) = sign | mnt;
            return;
        }

        exp = 1;
        for (; mnt > 0x00FFFFFF; mnt >>= 1, exp++) {
        }

        mnt &= 0x007FFFFF;
        if (exp >= 0xFF) {

            *reinterpret_cast<unsigned int*>(f) = sign | 0x7F7FFFFF;
            return;
        }

        *reinterpret_cast<unsigned int*>(f) = sign | (exp << 23) | mnt;
        return;
    }

    exp = exp + 3;

    if (exp >= 0xFF) {
        *reinterpret_cast<unsigned int*>(f) = sign | 0x7F7FFFFF;
        return;
    }

    *reinterpret_cast<unsigned int*>(f) = sign | (exp << 23) | mnt;
}