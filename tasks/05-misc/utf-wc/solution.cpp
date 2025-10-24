#include <iostream>
#include <stdint.h>
#include <stdio.h>

enum utf_fmt {
    BYTE_2 = 0xE0,
    BYTE_3 = 0xF0,
    BYTE_4 = 0xF8,
    BYTE_2_5_LITTLE_BIT = 0x1F,
    BYTE_3_4_LITTLE_BIT = 0x0F,
    BYTE_4_3_LITTLE_BIT = 0x07,
};

int main() {
    int total_chars = 0;
    int cyrillic_chars = 0;

    for (int ch; (ch = getchar()) != EOF;) {
        total_chars++;
        int codepoint = 0;

        if ((ch & 0x80) == 0) {
            codepoint = ch;
        }
        if ((ch & BYTE_2) == 0xC0) {
            codepoint = (ch & BYTE_2_5_LITTLE_BIT) << 6;
            codepoint = codepoint | (getchar() & 0x3f);  // 6 битов во 2 байте
        }
        if ((ch & BYTE_3) == 0xE0) {
            codepoint = (ch & BYTE_3_4_LITTLE_BIT) << 12;
            codepoint = (codepoint | (getchar() & 0x3f)) << 6 |
                        (getchar() & 0x3f);  //+6 битов в 2 и +6 битов в 3 байте
        }
        if ((ch & BYTE_4) == 0xf0) {
            codepoint = (ch & BYTE_4_3_LITTLE_BIT) << 18;
            codepoint = (codepoint | (getchar() & 0x3f)) << 12;
            codepoint = (codepoint | (getchar() & 0x3f)) << 6 |
                        (getchar() & 0x3f);  //+6 из 2 +6 из 3 +6 из 4
        }

        if (codepoint >= 0x0400 && codepoint <= 0x04FF) {
            cyrillic_chars++;
        }
    }

    std::cout << total_chars << ' ' << cyrillic_chars << std::endl;
    return 0;
}
