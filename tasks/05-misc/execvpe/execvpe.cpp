#include "execvpe.hpp"
#include <c-strings.hpp>
#include <cerrno>          // ENOENT ENOTDIR EACCES
#include <linux/limits.h>  // PATH_MAX
#include <syscalls.hpp>
#include <unistd.h>
const char* pathh = "/usr/local/bin:/bin:/usr/bin";

const char* slicer(const char** envp) {
    if (envp) {
        while (*envp != nullptr) {
            if (StrNCmp(*envp, "PATH=", 5) == 0) {
                return *envp + 5;
            }
            envp++;
        }
    }

    if (Environ) {
        for (char** ch = Environ; *ch != nullptr; ch++) {
            if (StrNCmp(*ch, "PATH=", 5) == 0) {
                return *ch + 5;
            }
        }
    }
    return pathh;
}

void copy(char* buf, const char* cpy, size_t cpy_len, const char* file) {
    if (cpy_len == 0) {
        buf[0] = '.';
        cpy_len = 1;
    } else {
        for (size_t i = 0; i < cpy_len; i++) {
            buf[i] = cpy[i];
        }
    }

    buf[cpy_len] = '/';
    cpy_len++;

    while (*file) {
        buf[cpy_len++] = *file++;
    }
    buf[cpy_len] = '\0';
}

int ExecVPE(const char* file, const char** argv, const char** envp) {
    if (file[0] == '\0') {
        return -1;
    }

    if (StrStr(file, "/") != nullptr) {
        ExecVE(file, argv, envp);
        return -1;
    }

    const char* path_env = slicer(envp);
    char buf[PATH_MAX];

    const char* tmp = path_env;
    while (*tmp) {
        const char* end = tmp;
        for (; *end && *end != ':'; end++)
            ;
        copy(buf, tmp, end - tmp, file);
        ExecVE(buf, argv, envp);
        if (Errno != ENOENT && Errno != ENOTDIR && Errno != EACCES) {
            return -1;
        }
        if (*end == ':') {
            tmp = end + 1;
        } else {
            tmp = end;
        }
    }

    return -1;
}