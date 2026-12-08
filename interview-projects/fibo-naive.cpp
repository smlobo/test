#include <cstdlib>
#include <iostream>
#include <string>

int fibo(int n) {
    if (n <= 1) {
        return 1;
    }

    return fibo(n-1) + fibo(n-2);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Usage: " << argv[0] << " <n>\n";
        std::exit(1);
    }

    int num = 0;
    try {
        num = std::stoi(argv[1]);
    } catch(...) {
        std::cout << "Could not parse " << argv[1] << " to int\n";
        std::exit(1);
    }
    std::cout << num << "th fibo = " << fibo(num) << "\n";

    std::exit(0);
}
