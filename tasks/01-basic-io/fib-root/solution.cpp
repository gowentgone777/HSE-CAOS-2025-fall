#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <sstream>
#include <string>
#include <unistd.h>

const int64_t MAXI = std::numeric_limits<int64_t>::max();

int64_t fib(int64_t n) {
    if (n <= 1) {
        return n;
    }

    int64_t a = 0, b = 1;
    for (int i = 2; i <= n; i++) {
        if (a > MAXI - b) {
            return 0;
        }
        int64_t temp = a + b;
        a = b;
        b = temp;
    }
    return b;
}

int64_t fib_root(int64_t n) {
    if (n == 0) {
        return -1;
    } else if (n == 1) {
        return 1;
    }

    int root = 0;
    while (fib(root + 1) <= n && fib(root + 1) != 0) {
        root++;
    }
    return root - 1;
}

int main() {
    char buf[2048];
    ssize_t ret = read(0, buf, sizeof(buf) - 1);
    if (ret <= 0) {
        return 1;
    }
    buf[ret] = '\0';

    char* ptr = buf;
    while (*ptr) {

        if (*ptr == '\n' || *ptr == ' ') {
            ptr++;
        }

        char* start = ptr;
        while (*ptr != '\n' && *ptr != ' ' && *ptr != 0) {
            ptr++;
        }
        if (!*ptr) {
            break;
        }
        unsigned long long n = strtoull(start, nullptr, 16);
        if (n > MAXI) {
            break;
        }
        unsigned long long root = fib_root(n);
        char out[1024];
        int len = snprintf(out, sizeof(out), "%llx\n", root);
        ssize_t wrote = write(1, out, len);
        if (wrote != len) {
            return 1;
        }
    }

    return 0;
}