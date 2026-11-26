#include "analytics.h"
#include <algorithm>

AnalyticsSummary calculateAnalytics(const std::vector<Record>& records) {
    AnalyticsSummary summary;

    if (records.empty()) {
        return summary;
    }

    summary.minValue = records.front().value;
    summary.maxValue = records.front().value;

    for (const auto& rec : records) {
        summary.total += rec.value;
        if (rec.value < summary.minValue) {
            summary.minValue = rec.value;
        }
        if (rec.value > summary.maxValue) {
            summary.maxValue = rec.value;
        }
        summary.byCategory[rec.category] += rec.value;
    }

    summary.average = summary.total / static_cast<double>(records.size());
    return summary;
}

void sortByValue(std::vector<Record>& records, bool descending) {
    std::sort(records.begin(), records.end(), [descending](const Record& a, const Record& b) {
        if (descending) {
            return a.value > b.value;
        }
        return a.value < b.value;
        });
}