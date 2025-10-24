#include "count-substrings.h"
#include <iostream>

SubstringsCount CountSubstrings(const char* s) {
    size_t cnt_os = 0;
    size_t cnt_rop = 0;
state_0:
    switch (*s++) {
    case 'o':
        goto state_o;
    case 'r':
        goto state_r;
    case '\0':
        goto finish;
    default:
        goto state_0;
    }
state_o:
    switch (*s++) {
    case 's':
        ++cnt_os;
        goto state_0;
    case 'o':
        goto state_o;
    case 'r':
        goto state_r;
    case '\0':
        goto finish;
    default:
        goto state_0;
    }
state_r:
    switch (*s++) {
    case 'o':
        goto state_ro;
    case 'r':
        goto state_r;
    case '\0':
        goto finish;
    default:
        goto state_0;
    }

state_p:
    switch (*s++) {
    case 'p':
        goto state_p;
    case 'r':
        goto state_r;
    case 'o':
        goto state_o;
    case '\0':
        goto finish;
    default:
        goto state_0;
    }

state_ro:
    switch (*s++) {
    case 'p':
        ++cnt_rop;
        goto state_p;
    case 'o':
        goto state_o;
    case 'r':
        goto state_r;
    case 's':
        ++cnt_os;
        goto state_0;
    case '\0':
        goto finish;
    default:
        goto state_0;
    }

finish:
    return SubstringsCount{cnt_rop, cnt_os};
}
