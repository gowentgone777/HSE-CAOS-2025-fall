#pragma once

#include <climits>
#include <iostream>
#include <string>
#include <string_view>
#include <unistd.h>
#include <utility>
#include <variant>

int WriteAll(int fd, const char* buf, size_t size) {
    size_t r = 0;
    while (r < size) {
        ssize_t ret = write(fd, buf + r, size - r);
        if (ret <= 0) {
            return errno;
        }
        r += ret;
    }
    return 0;
}

int ReadAll(int fd, std::string& s) {
    char buf[1024];
    while (true) {
        ssize_t ret = read(fd, buf, sizeof(buf));
        if (ret < 0) {
            return errno;
        }
        s.append(buf, ret);
        if (ret == 0) {
            break;
        }
    }
    return 0;
}

template <class F>
std::variant<std::pair<std::string, std::string>, int>
CaptureOutput(F&& f, std::string_view input) {
    int save_in = dup(0);
    if (save_in == -1) {
        return errno;
    }
    int save_out = dup(1);
    if (save_out == -1) {
        close(save_in);
        return errno;
    }
    int save_err = dup(2);
    if (save_err == -1) {
        close(save_in);
        close(save_out);
        return errno;
    }

    int pipe_in[2];
    int pipe_out[2];
    int pipe_err[2];
    if (pipe(pipe_in) == -1) {
        close(save_in);
        close(save_out);
        close(save_err);
        return errno;
    }
    if (pipe(pipe_out) == -1) {
        close(save_in);
        close(save_out);
        close(save_err);
        close(pipe_in[0]);
        close(pipe_in[1]);
        return errno;
    }

    if (pipe(pipe_err) == -1) {
        close(save_in);
        close(save_out);
        close(save_err);
        close(pipe_in[0]);
        close(pipe_in[1]);
        close(pipe_out[0]);
        close(pipe_out[1]);
        return errno;
    }

    if (dup2(pipe_in[0], 0) == -1 || dup2(pipe_out[1], 1) == -1 ||
        dup2(pipe_err[1], 2) == -1) {

        dup2(save_in, 0);
        dup2(save_out, 1);
        dup2(save_err, 2);

        close(save_in);
        close(save_out);
        close(save_err);

        close(pipe_in[0]);
        close(pipe_in[1]);
        close(pipe_out[0]);
        close(pipe_out[1]);
        close(pipe_err[0]);
        close(pipe_err[1]);
        return errno;
    }
    close(pipe_in[0]);
    close(pipe_out[1]);
    close(pipe_err[1]);
    int wret = WriteAll(pipe_in[1], input.data(), input.size());
    if (wret != 0) {

        dup2(save_in, 0);
        dup2(save_out, 1);
        dup2(save_err, 2);

        close(save_in);
        close(save_out);
        close(save_err);

        close(pipe_in[1]);
        close(pipe_out[0]);
        close(pipe_err[0]);
        return wret;
    }
    close(pipe_in[1]);
    std::string out;
    std::string err;
    f();

    dup2(save_in, 0);
    dup2(save_out, 1);
    dup2(save_err, 2);

    int ret = ReadAll(pipe_out[0], out);
    if (ret != 0) {
        close(save_in);
        close(save_out);
        close(save_err);

        close(pipe_out[0]);
        close(pipe_err[0]);
        close(pipe_out[1]);
        close(pipe_err[1]);

        return ret;
    }
    ret = ReadAll(pipe_err[0], err);
    if (ret != 0) {
        close(save_in);
        close(save_out);
        close(save_err);
        close(pipe_out[0]);
        close(pipe_err[0]);
        close(pipe_out[1]);
        close(pipe_err[1]);

        return ret;
    }
    close(save_in);
    close(save_out);
    close(save_err);
    close(pipe_out[0]);
    close(pipe_err[0]);
    close(pipe_out[1]);
    close(pipe_err[1]);

    return std::make_pair(std::move(out), std::move(err));
}