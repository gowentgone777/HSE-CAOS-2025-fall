#include <cstring>
#include <exception>
#include <fcntl.h>
#include <iostream>
#include <stdexcept>
#include <unistd.h>

struct Node {
    int32_t key;
    int32_t left_idx;
    int32_t right_idx;
};

int ReadAll(int fd, char* buf, size_t size) {
    size_t r = 0;
    while (r < size) {
        ssize_t ret = read(fd, buf + r, size - r);
        if (ret <= 0) {
            return -1;
        }
        r += ret;
    }
    return size;
}

int ReadTree(int fd, struct Node& node, int32_t idx) {

    char buf[sizeof(node)];
    off_t offset = static_cast<off_t>(idx) * sizeof(Node);
    if (lseek(fd, offset, SEEK_SET) == -1) {
        return -1;
    }
    ssize_t ret = ReadAll(fd, buf, sizeof(Node));
    if (ret == 1) {
        return -1;
    }
    memcpy(&node, buf, sizeof(Node));
    return 0;
}

int PostOreder(int fd, int32_t root) {

    Node node;
    int r = ReadTree(fd, node, root);
    if (r < 0) {
        throw std::runtime_error("read");
    }
    if (node.right_idx != 0) {
        PostOreder(fd, node.right_idx);
    }
    std::cout << node.key << '\n';
    if (node.left_idx != 0) {
        PostOreder(fd, node.left_idx);
    }
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        return 3;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        return 4;
    }
    try {
        PostOreder(fd, 0);
    } catch (std::exception& e) {
        close(fd);
        return 5;
    }
    close(fd);
    return 0;
}
