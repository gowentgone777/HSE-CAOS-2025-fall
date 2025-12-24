#include <arpa/inet.h>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

std::atomic SIG = 1;

void handler(int) {
    SIG = 0;
}

int main(int, char* argv[]) {
    struct sigaction sa = {};
    sa.sa_handler = handler;
    sigaction(SIGTERM, &sa, NULL);

    int fd = socket(AF_INET6, SOCK_DGRAM, 0);

    struct sockaddr_in6 server_addr = {};
    server_addr.sin6_family = AF_INET6;
    server_addr.sin6_port = htons(atoi(argv[1]));
    server_addr.sin6_addr = in6addr_any;

    if (bind(fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        close(fd);
        return 1;
    }

    char buf[2 << 12];
    struct sockaddr_in6 addr;

    while (SIG) {
        socklen_t addr_len = sizeof(addr);
        ssize_t ret =
            recvfrom(fd, buf, 1024, 0,
                     reinterpret_cast<struct sockaddr*>(&addr), &addr_len);
        if (ret < 0) {
            break;
        }

        buf[ret] = '\0';

        char addr_str[INET6_ADDRSTRLEN];
        inet_ntop(AF_INET6, &addr.sin6_addr, addr_str, sizeof(addr_str));
        printf("[%s:%d] %s\n", addr_str, ntohs(addr.sin6_port), buf);
        fflush(stdout);
    }

    close(fd);
    return 0;
}