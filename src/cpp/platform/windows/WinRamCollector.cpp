#include "platform/windows/WinRamCollector.h"
#include <windows.h>

double WinRamCollector::getRamPercentage(){
    uint64_t total = getRamTotalPhys();
    uint64_t avail = getRamAvailPhys();
    if (total == 0){
        return 0.0;
    }
    return 100.0 * (total - avail) / total;
}

uint64_t WinRamCollector::getRamTotalPhys(){
    MEMORYSTATUSEX states;
    states.dwLength = sizeof(states);
    if (!GlobalMemoryStatusEx(&states)){
        return 0;
    }
    return states.ullTotalPhys;
}

uint64_t WinRamCollector::getRamAvailPhys(){
    MEMORYSTATUSEX states;
    states.dwLength = sizeof(states);
    if (!GlobalMemoryStatusEx(&states)){
        return 0;
    }
    return states.ullAvailPhys;
}
