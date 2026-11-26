#include "parser.h"
#include "analytics.h"
#include "report.h"
#include <iostream>
#include <exception>

int main() {
    const std::string inputFilename = "data.csv";
    const std::string reportFilename = "report.txt";

    try {
        ParseResult data = parseCsvFile(inputFilename);

        std::cout << "\n--- Parsing Summary ---\n";
        std::cout << "Valid records: " << data.records.size() << '\n';
        std::cout << "Skipped lines: " << data.skippedLines << '\n';

        if (data.records.empty()) {
            std::cout << "No valid records to analyze.\n";
            return 0;
        }

        AnalyticsSummary stats = calculateAnalytics(data.records);
        sortByValue(data.records, true);

        std::cout << "\n--- Statistics ---\n";
        std::cout << "Total: " << stats.total << '\n';
        std::cout << "Average: " << stats.average << '\n';
        std::cout << "Min: " << stats.minValue << '\n';
        std::cout << "Max: " << stats.maxValue << '\n';

        std::cout << "\n--- By Category ---\n";
        for (const auto& [category, sum] : stats.byCategory) {
            std::cout << category << ": " << sum << '\n';
        }

        std::cout << "\n--- Sorted by Value (Desc) ---\n";
        for (const auto& rec : data.records) {
            std::cout << rec.category << " | " << rec.value << '\n';
        }

        writeReportToFile(reportFilename, inputFilename, data, stats, data.records);
        std::cout << "\nReport saved to '" << reportFilename << "'\n";
    }
    catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}