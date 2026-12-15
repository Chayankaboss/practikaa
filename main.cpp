#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>
#include <algorithm>
#include <iomanip>
#include <cstdlib>

struct Student {
    std::string raw_line;
    std::string fio;
    int year, month, day;
    double weight;
    double bmi;
    bool is_female;
};

bool endsWithNa(const std::string& patronymic) {
    static const std::regex na_pattern("(\xD0\xBD\xD0\xB0|\xD0\x9D\xD0\x90|\xED\xE0|\xCD\xC0)$");
    return std::regex_search(patronymic, na_pattern);
}

bool isYounger(const Student& a, const Student& b) {
    if (a.year != b.year) return a.year < b.year;
    if (a.month != b.month) return a.month < b.month;
    return a.day < b.day;
}

int main() {
    system("chcp 65001 > nul");

    std::ifstream file("students.txt");
    if (!file.is_open()) {
        std::cerr << "\xD0\x9E\xD1\x88\xD0\xB8\xD0\xB1\xD0\xBA\xD0\xB0: students.txt\n";
        return 1;
    }

    std::regex pattern(R"(^\s*(\S+\s+\S+\s+(\S+))\s*;\s*(\d{4})-(\d{2})-(\d{2})\s*;\s*(\d+)\s*;\s*(\d+)\s*$)");

    std::vector<Student> students;
    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::smatch match;
        if (std::regex_match(line, match, pattern)) {
            Student s;
            s.raw_line = line;
            s.fio = match.str(1);
            std::string patronymic = match.str(2);

            s.year = std::stoi(match.str(3));
            s.month = std::stoi(match.str(4));
            s.day = std::stoi(match.str(5));

            double height_cm = std::stod(match.str(6));
            s.weight = std::stod(match.str(7));

            double height_m = height_cm / 100.0;
            s.bmi = s.weight / (height_m * height_m);
            s.is_female = endsWithNa(patronymic);

            students.push_back(s);
        }
    }
    file.close();

    std::cout << "1. \xD0\xA1\xD0\xB0\xD0\xBC\xD1\x8B\xD0\xB9 \xD0\xBC\xD0\xBE\xD0\xBB\xD0\xBE\xD0\xB4\xD0\xBE\xD0\xB9 \xD1\x81\xD1\x82\xD1\x83\xD0\xB4\xD0\xB5\xD0\xBD\xD1\x82-\xD0\xB4\xD0\xB5\xD0\xB2\xD1\x83\xD1\x88\xD0\xBA\xD0\xB0:\n";
    const Student* youngest_female = nullptr;
    for (const auto& s : students) {
        if (s.is_female) {
            if (!youngest_female || isYounger(*youngest_female, s)) {
                youngest_female = &s;
            }
        }
    }
    if (youngest_female) {
        std::cout << youngest_female->raw_line << "\n";
    }

    std::cout << "-------------------------------------------------------------------\n";

    std::cout << "2. \xD0\xA4\xD0\x98\xD0\x9E \xD0\xB8 \xD0\xB2\xD0\xB5\xD1\x81 \xD0\xB2\xD1\x81\xD0\xB5\xD1\x85 \xD1\x81\xD1\x82\xD1\x83\xD0\xB4\xD0\xB5\xD0\xBD\xD1\x82\xD0\xBE\xD0\xB2:\n";
    for (const auto& s : students) {
        std::string short_info = std::regex_replace(s.raw_line, pattern, "$1 ; $7 \xD0\xBA\xD0\xB3");
        std::cout << short_info << "\n";
    }

    std::cout << "-------------------------------------------------------------------\n";

    std::cout << "3. \xD0\xA1\xD1\x82\xD1\x83\xD0\xB4\xD0\xB5\xD0\xBD\xD1\x82 \xD1\x81 \xD0\xBC\xD0\xB0\xD0\xBA\xD1\x81\xD0\xB8\xD0\xBC\xD0\xB0\xD0\xBB\xD1\x8C\xD0\xBD\xD1\x8B\xD0\xBC \xD0\x98\xD0\x9C\xD0\xA2:\n";
    if (!students.empty()) {
        auto max_bmi_it = std::max_element(students.begin(), students.end(),
            [](const Student& a, const Student& b) {
                return a.bmi < b.bmi;
            });

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "(\xD0\x98\xD0\x9C\xD0\xA2 = " << max_bmi_it->bmi << ") " << max_bmi_it->raw_line << "\n";
    }

    return 0;
}

