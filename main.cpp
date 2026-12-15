#include <iostream>
#include <vector>
#include <io.h>
#include <fcntl.h>

int main() {
    _setmode(_fileno(stdout), _O_U16TEXT);

    std::vector<int> numbers = {3, 7, 7, 12, 19, 25, 25, 40, 58, 91};

    std::wcout << L"Исходный вектор: ";
    for (auto it = numbers.cbegin(); it != numbers.cend(); ++it) {
        std::wcout << *it << L" ";
    }
    std::wcout << L"\n";
    bool isNonDecreasing = true;

    if (numbers.size() > 1) {
        for (auto it = numbers.cbegin(); it < numbers.cend() - 1; ++it) {
            if (*(it + 1) < *it) {
                isNonDecreasing = false;
                break;
            }
        }
    }
    if (isNonDecreasing) {
        std::wcout << L"Результат: вектор упорядочен по неубыванию.\n";
    } else {
        std::wcout << L"Результат: вектор НЕ упорядочен по неубыванию.\n";
    }

    return 0;
}




