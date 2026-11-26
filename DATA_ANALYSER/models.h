#pragma once

#include <string>
#include <vector>

// Одна валидная запись из CSV-файла
struct Record {
    std::string category;
    double value = 0.0;
};

// Результат чтения и парсинга всего файла
struct ParseResult {
    std::vector<Record> records;
    int skippedLines = 0; // Сколько пустых или битых строк пропустили
};