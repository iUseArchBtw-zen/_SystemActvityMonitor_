#include "utils/TextUtils.h"
#include <iomanip>
#include <sstream>

namespace textutils{

std::string toLower(const std::string &text){
    std::string result = text;
    for (size_t i = 0; i < result.size(); i++){
        if (result[i] >= 'A' && result[i] <= 'Z'){
            result[i] = result[i] - 'A' + 'a';
        }
    }
    return result;
}

bool isNumber(const std::string &text){
    if (text.empty() || text.size() > 4){
        return false;
    }
    for (size_t i = 0; i < text.size(); i++){
        if (text[i] < '0' || text[i] > '9'){
            return false;
        }
    }
    return true;
}

size_t utf8Length(const std::string &text){
    size_t length = 0;
    for (size_t i = 0; i < text.size(); i++){
        unsigned char c = text[i];
        if ((c & 0xC0) != 0x80){
            length++;
        }
    }
    return length;
}

std::string padRight(const std::string &text, size_t width){
    size_t length = utf8Length(text);
    if (length >= width){
        return text + " ";
    }
    return text + std::string(width - length, ' ');
}

std::string twoDigits(int64_t value){
    if (value < 10){
        return "0" + std::to_string(value);
    }
    return std::to_string(value);
}

std::string formatNumber(double value, int precision){
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(precision) << value;
    return stream.str();
}

std::string formatPercent(double value){
    return formatNumber(value, 1) + " %";
}

std::string formatDuration(int64_t seconds){
    if (seconds < 0){
        seconds = 0;
    }
    int64_t hours = seconds / 3600;
    int64_t minutes = (seconds % 3600) / 60;
    int64_t secs = seconds % 60;

    if (hours > 0){
        return std::to_string(hours) + " год " + twoDigits(minutes) + " хв " + twoDigits(secs) + " с";
    }
    if (minutes > 0){
        return std::to_string(minutes) + " хв " + twoDigits(secs) + " с";
    }
    return std::to_string(secs) + " с";
}

}
