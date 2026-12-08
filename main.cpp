#include <iostream>
#include <string>
#include <cctype>

bool isPalindrome(const std::string& str, int left, int right) {
    if (left >= right) {
        return true;
    }
    if (str[left] == ' ') {
        return isPalindrome(str, left + 1, right);
    }
    if (str[right] == ' ') {
        return isPalindrome(str, left, right - 1);
    }
    char leftChar = static_cast<char>(std::tolower(static_cast<unsigned char>(str[left])));
    char rightChar = static_cast<char>(std::tolower(static_cast<unsigned char>(str[right])));

    if (leftChar != rightChar) {
        return false;
    }
    return isPalindrome(str, left + 1, right - 1);
}

int main() {
    std::string str;
    std::cout << "Введите строку (на латинице): ";
    std::getline(std::cin, str);

    int length = static_cast<int>(str.length());

    if (isPalindrome(str, 0, length - 1)) {
        std::cout << "Результат: YES (это палиндром)" << std::endl;
    } else {
        std::cout << "Результат: NO (это не палиндром)" << std::endl;
    }

    std::cout << "Длина введённой строки: " << length << std::endl;

    return 0;
}


