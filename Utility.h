#include <cmath>
#include <format>
#include <string>

inline std::string FormatPrice(double amount)
{
    double rounded = std::round(amount * 100.0) / 100.0;
    bool isNegative = rounded < 0.0;

    // Format to 2 decimal places without sign
    std::string raw = std::format("{:.2f}", std::abs(rounded));

    // Insert commas every 3 digits before the decimal point
    size_t decimalPos = raw.find('.');
    for (int i = static_cast<int>(decimalPos) - 3; i > 0; i -= 3)
    {
        raw.insert(i, ",");
    }

    return (isNegative ? "-$" : "$") + raw;
}