#pragma once
#include <cstdint>
#include <string>

struct Snapshot{
    int64_t timeStamp = 0;
    uint32_t intervalSec = 0;
    double cpu = 0.0;
    double ram = 0.0;
    uint32_t keyPresses = 0;
    uint32_t mouseClicks = 0;
    double mouseDistance = 0.0;
    uint32_t windowSwitches = 0;
    uint32_t windowsOpened = 0;
    std::string activeProcess;
    uint32_t idleSeconds = 0;
    bool idle = false;
};
