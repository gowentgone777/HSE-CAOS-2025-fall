#include "c-strings.hpp"
#include <unistd.h>

char* StrDup(const char* str) {
    if (str == nullptr) {
        return nullptr;
    }
    size_t size_str = 0;
    while (str[size_str] != '\0') {
        size_str++;
    }
    char* ptr = new char[size_str + 1];
    for (size_t i = 0; i < size_str + 1; i++) {
        ptr[i] = str[i];
    }
    return ptr;
}

char* StrNDup(const char* str, size_t limit) {
    if (str == nullptr) {
        return nullptr;
    }

    size_t size_s = 0;
    while (size_s < limit && str[size_s] != '\0') {
        size_s++;
    }

    char* ptr = new char[size_s + 1];
    for (size_t i = 0; i < size_s; i++) {
        ptr[i] = str[i];
    }
    ptr[size_s] = '\0';
    return ptr;
}

char* AStrCat(const char* s1, const char* s2) {
    if (s1 == nullptr && s2 == nullptr) {
        return nullptr;
    }
    if (s1 == nullptr) {
        return StrDup(s2);
    } else if (s2 == nullptr) {
        return StrDup(s1);
    }

    size_t size_s1 = 0, size_s2 = 0;
    while (s1[size_s1] != '\0') {
        size_s1++;
    }

    while (s2[size_s2] != '\0') {
        size_s2++;
    }

    char* ptr = new char[size_s2 + size_s1 + 1];
    for (size_t i = 0; i < size_s1; i++) {
        ptr[i] = s1[i];
    }
    for (size_t i = 0; i < size_s2; i++) {
        ptr[size_s1 + i] = s2[i];
    }
    ptr[size_s1 + size_s2] = '\0';

    return ptr;
}

void Deallocate(char* str) {
    delete[] str;
}
