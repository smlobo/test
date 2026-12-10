#include "../C++/utilities.h"

#include <iostream>
#include <vector>

int quick_select(std::vector<int> i, unsigned index) {
    // base case
    if (i.size() == 1) {
        return i[0];
    }

    // std::cout << "qs: " << i << " [" << index << "]\n";
    int randomIndex = randomInt(0, i.size());
    int pivot = i[randomIndex];
    std::vector<int> less = {};
    std::vector<int> more = {};
    for (int x : i) {
        if (x < pivot)
            less.emplace_back(x);
        else
            more.emplace_back(x);
    }

    if (index <= less.size()) {
        return quick_select(less, index);
    } else {
        return quick_select(more, index - less.size());
    }
}

int main() {
    std::vector<int> input = {5, 2, 8, -3, 4, -8, 1};

    std::cout << "Input: {" << input << "} 4 = " << quick_select(input, 4) 
        << "\n";
    std::cout << "Input: {" << input << "} 4 = " << quick_select(input, 1) 
        << "\n";
    std::cout << "Input: {" << input << "} 4 = " << quick_select(input, 7) 
        << "\n";
    std::cout << "Input: {" << input << "} 4 = " << quick_select(input, 2) 
        << "\n";
}
