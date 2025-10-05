#include <cstdint>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

using DataType = int32_t;

int main(int argc, char** argv) {
    if (argc != 4) {

        exit(EXIT_FAILURE);
    }

    const char* output_file = argv[1];
    int rows, cols;
    int res = sscanf(argv[2], "%d", &rows);
    res = sscanf(argv[3], "%d", &cols);
    int fd = open(output_file, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        return 1;
    }
    int file_size = rows * cols * sizeof(int);
    res = ftruncate(fd, file_size);

    int* mp = static_cast<int*>(
        mmap(0, file_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0));
    if (mp == MAP_FAILED) {
        close(fd);
    }

    int row_u = 0, row_d = rows - 1, col_l = 0, col_r = cols - 1;
    int num = 1;

    while (row_u <= row_d && col_l <= col_r) {
        for (int i = col_l; i <= col_r; i++) {
            mp[row_u * cols + i] = num++;
        }
        row_u++;

        for (int i = row_u; i <= row_d; i++) {
            mp[i * cols + col_r] = num++;
        }
        col_r--;

        if (row_u <= row_d) {
            for (int i = col_r; i >= col_l; i--) {
                mp[row_d * cols + i] = num++;
            }
            row_d--;
        }

        if (col_l <= col_r) {
            for (int i = row_d; i >= row_u; i--) {
                mp[i * cols + col_l] = num++;
            }
            col_l++;
        }
    }
    res = munmap(mp, file_size);
    if (res == -1) {
        close(fd);
    }
    close(fd);
    return 0;
}
