#include "utils/TimeUtils.h"
#include "utils/TextUtils.h"
#include <chrono>

namespace timeutils{

int64_t nowSeconds(){
    return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

std::tm toLocal(int64_t timeStamp){
    std::time_t time = timeStamp;
    std::tm local = {};
    localtime_s(&local, &time);
    return local;
}

int hourOf(int64_t timeStamp){
    return toLocal(timeStamp).tm_hour;
}

std::string dayKey(int64_t timeStamp){
    std::tm t = toLocal(timeStamp);
    return std::to_string(t.tm_year + 1900) + "-" + textutils::twoDigits(t.tm_mon + 1) + "-" + textutils::twoDigits(t.tm_mday);
}

std::string formatTime(int64_t timeStamp){
    std::tm t = toLocal(timeStamp);
    return textutils::twoDigits(t.tm_hour) + ":" + textutils::twoDigits(t.tm_min) + ":" + textutils::twoDigits(t.tm_sec);
}

std::string formatDateTime(int64_t timeStamp){
    return dayKey(timeStamp) + " " + formatTime(timeStamp);
}

int64_t startOfToday(){
    std::tm t = toLocal(nowSeconds());
    t.tm_hour = 0;
    t.tm_min = 0;
    t.tm_sec = 0;
    t.tm_isdst = -1;
    return std::mktime(&t);
}

}
