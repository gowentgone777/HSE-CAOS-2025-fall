#include <cctype>  // std::isdigit
#include <string>
#include <unistd.h>

int main() {
    char buf[1024];
    ssize_t ret = read(0, buf, sizeof(buf) - 1);
    if (ret <= -1) {
        return 1;
    }
    unsigned long long sum = 0;
    for (ssize_t i = 0; i < ret; i++) {
        if (std::isdigit(buf[i])) {
            sum += buf[i] - '0';
        }
    }

    std::string kek = std::to_string(sum) + '\n';

    if (write(1, kek.c_str(), kek.size())) {
        return 0;
    } else {
        return 1;
    }
}