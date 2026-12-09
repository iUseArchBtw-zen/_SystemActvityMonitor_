#pragma once
#include <cstdint>
#include <string>

namespace textutils{
    std::string toLower(const std::string &text);
    bool isNumber(const std::string &text);
    size_t utf8Length(const std::string &text);
    std::string padRight(const std::string &text, size_t width);
    std::string twoDigits(int64_t value);
    std::string formatNumber(double value, int precision);
    std::string formatPercent(double value);
    std::string formatDuration(int64_t seconds);
}
