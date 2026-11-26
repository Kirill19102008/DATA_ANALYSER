#include "parser.h"
#include <iostream>
#include <exception>

int main() {
    const std::string filename = "data.csv";

    try {
        ParseResult data = parseCsvFile(filename);

        std::cout << "\n--- Parsing Summary ---\n";
        std::cout << "Valid records: " << data.records.size() << '\n';
        std::cout << "Skipped lines: " << data.skippedLines << "\n\n";

        for (const auto& rec : data.records) {
            std::cout << "Category: " << rec.category << " | Value: " << rec.value << '\n';
        }
    }
    catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
