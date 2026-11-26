#include "parser.h"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include "models.h"

namespace {
    // Вспомогательная функция: убирает пробелы и символы \r в начале и конце строки
    std::string trim(const std::string& str) {
        const std::string whitespace = " \t\r\n";
        const size_t first = str.find_first_not_of(whitespace);
        if (first == std::string::npos) {
            return "";
        }
        const size_t last = str.find_last_not_of(whitespace);
        return str.substr(first, last - first + 1);
    }
}

ParseResult parseCsvFile(const std::string& filepath) {
    ParseResult result;
    std::ifstream file(filepath);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filepath);
    }

    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;
        std::string cleanedLine = trim(line);

        // Пропускаем пустые строки
        if (cleanedLine.empty()) {
            ++result.skippedLines;
            continue;
        }

        // Ищем разделитель ';'
        size_t delimiterPos = cleanedLine.find(';');
        if (delimiterPos == std::string::npos) {
            std::cerr << "[Warning] Line " << lineNumber << ": missing ';' delimiter\n";
            ++result.skippedLines;
            continue;
        }

        std::string category = trim(cleanedLine.substr(0, delimiterPos));
        std::string valueStr = trim(cleanedLine.substr(delimiterPos + 1));

        if (category.empty() || valueStr.empty()) {
            std::cerr << "[Warning] Line " << lineNumber << ": empty category or value\n";
            ++result.skippedLines;
            continue;
        }

        // Пытаемся превратить вторую часть в число double
        try {
            size_t processedChars = 0;
            double value = std::stod(valueStr, &processedChars);

            // Проверяем, что вся строка была числом (а не "12.5abc")
            if (processedChars != valueStr.size()) {
                throw std::invalid_argument("Trailing characters in number");
            }

            result.records.push_back(Record{ category, value });
        }
        catch (const std::exception&) {
            std::cerr << "[Warning] Line " << lineNumber << ": invalid number '" << valueStr << "'\n";
            ++result.skippedLines;
        }
    }

    return result;
}