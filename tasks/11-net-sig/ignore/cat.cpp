#include <signal.h>
#include <string.h>
#include <unistd.h>

const char HANDLER_MESSAGE[] = "We communicate on my terms.\n";
const size_t BUFFER_SIZE = 4096;

void writeall(int fd, const char* buf, size_t size) {
    size_t wrote = 0;
    while (wrote != size) {
        ssize_t res = write(fd, buf + wrote, size - wrote);
        if (res == -1 || res == 0) {
            return;
        }
        wrote += res;
    }
}

static void handler(int) noexcept {
    // writeall(STDOUT_FILENO, HANDLER_MESSAGE, strlen(HANDLER_MESSAGE));
    ssize_t ret = write(1, HANDLER_MESSAGE, strlen(HANDLER_MESSAGE));
    if (ret < 0) {
        return;
    }
}

int main() {
    signal(SIGTERM, handler);
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    while ((bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer))) > 0) {
        writeall(STDOUT_FILENO, buffer, bytes_read);
    }
    return 0;
}