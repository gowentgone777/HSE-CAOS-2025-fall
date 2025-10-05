#include <cstdint>
#include <cstdio>
#include <fcntl.h>
#include <iomanip>
#include <ios>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

using DataType = double;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        perror("few arguments");
        return -1;
    }
    struct stat st;
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("can't open");
        exit(1);
    }
    if (fstat(fd, &st) == -1) {
        close(fd);
        return -2;
    }
    int input_size = st.st_size;

    DataType* file = static_cast<DataType*>(
        mmap(NULL, input_size, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0));
    if (file == MAP_FAILED) {
        perror("bad mapping");
        return -2;
    }

    size_t size_vector = input_size / sizeof(DataType);
    double sumi = 0;
    for (size_t i = 0; i < size_vector; i++) {
        sumi += file[i];
    }

    double hex_sr = sumi / size_vector;
    std::printf("%a\n", hex_sr);
    // std::cout << std::hexfloat << hex_sr << std::endl;
    if (munmap(file, input_size) == -1) {
        perror("failed with closing");
    }
    close(fd);
    return 0;
}
