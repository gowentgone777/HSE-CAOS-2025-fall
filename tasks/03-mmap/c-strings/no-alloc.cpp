#include "c-strings.hpp"

size_t StrLen(const char* str) {
    if (str == nullptr) {
        return 0;
    }
    size_t size = 0;
    while (str[size] != '\0') {
        size++;
    }
    return size;
}

size_t StrNLen(const char* str, size_t limit) {
    if (str == nullptr) {
        return 0;
    }
    size_t size = 0;
    while (str[size] != '\0' && size < limit) {
        size++;
    }
    return size;
}

int StrCmp(const char* lhs, const char* rhs) {
    size_t size = 0;
    while (lhs[size] != '\0' && rhs[size] != '\0') {
        if (lhs[size] != rhs[size]) {
            return static_cast<unsigned char>(lhs[size]) -
                   static_cast<unsigned char>(rhs[size]);
        }
        size++;
    }

    return static_cast<unsigned char>(lhs[size]) -
           static_cast<unsigned char>(rhs[size]);
}

int StrNCmp(const char* lhs, const char* rhs, size_t limit) {
    if (lhs == nullptr || rhs == nullptr) {
        return 0;
    }

    for (size_t i = 0; i < limit; i++) {
        if (lhs[i] == '\0' || rhs[i] == '\0') {
            return static_cast<unsigned char>(lhs[i]) -
                   static_cast<unsigned char>(rhs[i]);
        }
        if (lhs[i] != rhs[i]) {
            return static_cast<unsigned char>(lhs[i]) -
                   static_cast<unsigned char>(rhs[i]);
        }
    }
    return 0;
}

char* StrCat(char* s1, const char* s2) {
    if (s1 == nullptr && s2 == nullptr) {
        return nullptr;
    }
    if (s1 == nullptr) {
        return s1;
    } else if (s2 == nullptr) {
        return s1;
    }
    size_t size_s1 = 0, size_s2 = 0;
    while (s1[size_s1] != '\0') {
        size_s1++;
    }

    while (s2[size_s2] != '\0') {
        s1[size_s1 + size_s2] = s2[size_s2];
        size_s2++;
    }

    s1[size_s1 + size_s2] = '\0';
    return s1;
}

const char* StrStr(const char* haystack, const char* needle) {
    if (haystack == nullptr) {
        return nullptr;
    }
    if (needle == nullptr) {
        return nullptr;
    }
    if (*needle == '\0') {
        return haystack;
    }
    for (size_t i = 0; haystack[i] != '\0'; i++) {
        size_t size = 0;
        while (needle[size] != '\0' && haystack[i + size] == needle[size]) {
            size++;
        }
        if (needle[size] == '\0') {
            return haystack + i;
        }
    }
    return nullptr;
}
