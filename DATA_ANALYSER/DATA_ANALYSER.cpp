#include <iostream>
#include <fstream>
#include <string>

int main() {
    const std::string filename = "data.csv";
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: could not open file '" << filename << "'\n";
        return 1;
    }

    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;
        std::cout << lineNumber << ": " << line << '\n';
    }

    return 0;
}