#include <cstdlib>
#include <dlfcn.h>
#include <iomanip>
#include <iostream>
#include <stdio.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        return 1;
    }

    void* lib = dlopen("libm.so.6", RTLD_LAZY);
    if (!lib) {
        return 1;
    }

    typedef double (*cmath_)(double);
    cmath_ func = (cmath_)dlsym(lib, argv[1]);
    double n;
    while (scanf("%lf", &n) == 1) {
        double result = func(n);
        std::cout << std::setprecision(10) << result << '\n';
    }

    dlclose(lib);

    return 0;
}