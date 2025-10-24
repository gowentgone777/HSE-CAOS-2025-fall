#include <cstdlib>
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    if (argc < 2) {
        return 1;
    }

    std::ofstream tmp("/tmp/solved.cpp");
    tmp << "void fd() {" << argv[1] << "\n}";
    tmp.close();
    if (system("g++ -fsyntax-only /tmp/solved.cpp 2>stdin") != 0) {
        std::cout << "Invalid" << '\n';
        return 0;
    }
    std::cout << "Valid" << '\n';
    return 0;
}