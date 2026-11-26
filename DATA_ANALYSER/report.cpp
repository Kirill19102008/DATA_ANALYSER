#include "report.h"
#include <fstream>
#include <iomanip>
#include <stdexcept>

void writeReportToFile(
    const std::string& outputPath,
    const std::string& sourceFile,
    const ParseResult& parseResult,
    const AnalyticsSummary& stats,
    const std::vector<Record>& sortedRecords
) {
    std::ofstream out(outputPath);
    if (!out.is_open()) {
        throw std::runtime_error("Could not open report file for writing: " + outputPath);
    }

    out << "========================================\n";
    out << "           DATA ANALYZER REPORT         \n";
    out << "========================================\n";
    out << "Source file:     " << sourceFile << "\n";
    out << "Valid records:   " << parseResult.records.size() << "\n";
    out << "Skipped lines:   " << parseResult.skippedLines << "\n\n";

    out << std::fixed << std::setprecision(2);
    out << "--- Overall Statistics ---\n";
    out << "Total:           " << stats.total << "\n";
    out << "Average:         " << stats.average << "\n";
    out << "Min:             " << stats.minValue << "\n";
    out << "Max:             " << stats.maxValue << "\n\n";

    out << "--- Totals by Category ---\n";
    for (const auto& [category, sum] : stats.byCategory) {
        out << "  " << std::left << std::setw(18) << category << sum << "\n";
    }
    out << "\n";

    out << "--- Records Sorted by Value (Desc) ---\n";
    for (size_t i = 0; i < sortedRecords.size(); ++i) {
        out << "  " << (i + 1) << ". "
            << std::left << std::setw(18) << sortedRecords[i].category
            << sortedRecords[i].value << "\n";
    }
}