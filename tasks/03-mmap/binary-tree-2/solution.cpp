#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

struct Node {
    int32_t key;
    int32_t left_idx;
    int32_t right_idx;
};

void reverse_tree(struct Node* node, int32_t in) {
    if (in == -1) {
        return;
    }
    const struct Node* n = &node[in];
    if (n->right_idx > 0) {
        reverse_tree(node, n->right_idx);
    }
    printf("%d\n", n->key);
    if (n->left_idx > 0) {
        reverse_tree(node, n->left_idx);
    }
}

int main(int argc, char* argv[]) {

    if (argc < 2) {
        return -2;
    }

    int fd = open(argv[1], O_RDWR);
    if (fd == -1) {
        perror("can't open");
        exit(1);
    }
    struct stat st;

    if (fstat(fd, &st) == -1) {
        close(fd);
        exit(1);
    }
    int input_size = st.st_size;

    struct Node* filename = static_cast<Node*>(
        mmap(NULL, input_size, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0));
    if (filename == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    reverse_tree(filename, 0);
    if (munmap(filename, st.st_size) == -1) {
        perror("munmap");
        exit(1);
    }
    close(fd);
    return 0;
}