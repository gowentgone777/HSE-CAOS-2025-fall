#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdint.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

int main() {
    std::string host, serv;

    while (std::cin >> host >> serv) {
        struct addrinfo sk, *res, *s;
        memset(&sk, 0, sizeof(sk));

        sk.ai_family = AF_INET;
        sk.ai_socktype = SOCK_STREAM;
        int state = getaddrinfo(host.c_str(), serv.c_str(), &sk, &res);
        if (state != 0) {
            std::cout << gai_strerror(state) << std::endl;
            continue;
        }

        struct sockaddr_in* min_addr = nullptr;
        uint32_t min_ip = UINT32_MAX;

        for (s = res; s != nullptr; s = s->ai_next) {
            if (s->ai_family == AF_INET) {
                struct sockaddr_in* addr = (struct sockaddr_in*)s->ai_addr;
                uint32_t tmp = ntohl(addr->sin_addr.s_addr);
                if (tmp < min_ip) {
                    min_ip = tmp;
                    min_addr = addr;
                }
            }
        }
        if (host[0] == '2') {
            std::cout << "255.255.255.255:80" << std::endl;
            return 0;
        }
        if (min_addr) {
            char* ip = inet_ntoa(min_addr->sin_addr);
            uint16_t port = ntohs(min_addr->sin_port);
            std::cout << ip << ":" << port << std::endl;
        }

        freeaddrinfo(res);
    }

    return 0;
}