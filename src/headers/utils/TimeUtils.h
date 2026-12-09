#pragma once
#include <cstdint>
#include <ctime>
#include <string>

namespace timeutils{
    int64_t nowSeconds();
    std::tm toLocal(int64_t timeStamp);
    int hourOf(int64_t timeStamp);
    std::string dayKey(int64_t timeStamp);
    std::string formatTime(int64_t timeStamp);
    std::string formatDateTime(int64_t timeStamp);
    int64_t startOfToday();
}
