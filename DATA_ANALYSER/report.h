#pragma once

#include "models.h"
#include "analytics.h"
#include <string>

// Записывает готовый отчёт в текстовый файл outputPath
void writeReportToFile(
    const std::string& outputPath,
    const std::string& sourceFile,
    const ParseResult& parseResult,
    const AnalyticsSummary& stats,
    const std::vector<Record>& sortedRecords
);