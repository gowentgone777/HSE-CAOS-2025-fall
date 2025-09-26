#include <iostream>

#include <iostream>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, const char* argv[]) {

    for (int i = 1; i < argc; i++) {
        struct stat statbuf;
        if (lstat(argv[i], &statbuf) != 0) {
            std::cout << argv[i] << ' ' << "(missing)" << std::endl;
            continue;
        }
        if (S_ISLNK(statbuf.st_mode)) {
            if (stat(argv[i], &statbuf) != 0) {
                std::cout << argv[i] << ' ' << "(broken symlink)" << std::endl;
            } else {
                switch (statbuf.st_mode & S_IFMT) {
                case S_IFDIR:
                    std::cout << argv[i] << std::endl;
                    break;
                case S_IFREG:
                    std::cout << argv[i] << std::endl;
                    break;
                }
            }
        } else {
            switch (statbuf.st_mode & S_IFMT) {
            case S_IFDIR:
                std::cout << argv[i] << std::endl;
                break;
            case S_IFREG:
                std::cout << argv[i] << std::endl;
                break;
            }
        }
    }
    return 0;
}