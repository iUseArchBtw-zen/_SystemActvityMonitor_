#include "platform/windows/WinCpuCollector.h"
#include <windows.h>

namespace{
    uint64_t to64(const FILETIME &ft){
        return (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    }
}

bool WinCpuCollector::readTimes(uint64_t &idle, uint64_t &total){
    FILETIME idleTime, kernelTime, userTime;
    if (!GetSystemTimes(&idleTime, &kernelTime, &userTime)){
        return false;
    }
    idle = to64(idleTime);
    total = to64(kernelTime) + to64(userTime);
    return true;
}

double WinCpuCollector::getCpu(){
    if (!hasPrevious){
        if (!readTimes(prevIdle, prevTotal)){
            return 0.0;
        }
        hasPrevious = true;
        Sleep(200);
    }

    uint64_t idle = 0;
    uint64_t total = 0;
    if (!readTimes(idle, total)){
        return 0.0;
    }

    uint64_t idleDelta = idle - prevIdle;
    uint64_t totalDelta = total - prevTotal;
    prevIdle = idle;
    prevTotal = total;

    if (totalDelta == 0){
        return 0.0;
    }

    double usage = 100.0 * (totalDelta - idleDelta) / totalDelta;
    if (usage < 0.0){
        usage = 0.0;
    }
    if (usage > 100.0){
        usage = 100.0;
    }
    return usage;
}
