#include <dirent.h>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

void rec(const std::string& input, const std::string& now) {
    auto dir = opendir(input.c_str());
    while (auto entry = readdir(dir)) {
        if ((entry->d_name[0] == '.' && entry->d_name[1] == '.') ||
            (entry->d_name[0] == '.' && entry->d_name[1] == '\0')) {
            continue;
        }
        std::string current_dir;
        if (now.empty()) {
            current_dir = entry->d_name;
        } else {
            current_dir = now + "/" + entry->d_name;
        }
        switch (entry->d_type) {
        case DT_DIR:
            std::cout << "d " << current_dir << '/' << '\n';
            {
                std::string rec_path = input;
                if (input.back() != '/') {
                    rec_path += "/";
                }
                rec_path += entry->d_name;
                rec(rec_path, current_dir);
            }

            break;
        case DT_REG:
            if (current_dir.back() == '.') {
                break;
            }
            std::cout << "f" << ' ' << current_dir << '\n';
            break;
        case DT_LNK:
            if (current_dir.back() == '.') {
                break;
            }
            std::cout << "l" << ' ' << current_dir << '\n';
            break;
        }
    }
    closedir(dir);
}

int main(int argc, const char* argv[]) {
    if (argc < 2) {
        perror("not enough arguments");
    }
    rec(argv[1], "");

    return 0;
}