#include <iostream>
#include <string>

int countCharacters(const std::string& str, char ch) {
    int count = 0;
    for (char currentCh : str) {
        if (currentCh == ch) {
            count++;
        }
    }
    return count;
}

int main() {
    std::string fullName;
    std::cout << "Enter full name (e.g., Smith John Doe): ";
    std::getline(std::cin, fullName);


    std::cout << "String length: " << fullName.length() << std::endl;


    size_t firstSpace = fullName.find(' ');

    if (firstSpace == std::string::npos) {
        std::cout << "Error: the string must contain at least one space to separate Last Name and First Name." << std::endl;
        return 1;
    }
    std::cout << "Position of the first space: " << firstSpace << std::endl;


    std::string lastName = fullName.substr(0, firstSpace);
    std::cout << "Last Name: " << lastName << std::endl;


    size_t secondSpace = fullName.find(' ', firstSpace + 1);
    std::string firstName;

    if (secondSpace == std::string::npos) {

        firstName = fullName.substr(firstSpace + 1);
    } else {

        firstName = fullName.substr(firstSpace + 1, secondSpace - (firstSpace + 1));
    }
    std::cout << "First Name: " << firstName << std::endl;


    std::string initName = firstName.substr(0, 1);
    std::string initMiddle = "";


    if (secondSpace != std::string::npos && secondSpace + 1 < fullName.length()) {
        initMiddle = fullName.substr(secondSpace + 1, 1);
    }


    std::string formattedName = lastName + "_" + initName + "." + (initMiddle.empty() ? "" : initMiddle + ".");
    std::cout << "Formatted result: " << formattedName << std::endl;

    std::cout << "-------------------------------------------" << std::endl;


    if (std::cin.peek() == '\n') {
        std::cin.ignore();
    }

    char targetChar;
    std::cout << "Enter a character to count its occurrences in the full name: ";
    std::cin >> targetChar;


    int occurrences = countCharacters(fullName, targetChar);
    std::cout << "The character '" << targetChar << "' appears " << occurrences << " time(s) in the name." << std::endl;

    return 0;
}
