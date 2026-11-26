#pragma once

#include "models.h"
#include <map>
#include <string>

struct AnalyticsSummary {
    double total = 0.0;
    double average = 0.0;
    double minValue = 0.0;
    double maxValue = 0.0;
    std::map<std::string, double> byCategory; // Сумма по каждой категории
};

// Считает общую статистику и суммы по категориям
AnalyticsSummary calculateAnalytics(const std::vector<Record>& records);

// Сортирует записи по значению: descending = true (по убыванию), false (по возрастанию)
void sortByValue(std::vector<Record>& records, bool descending = true);