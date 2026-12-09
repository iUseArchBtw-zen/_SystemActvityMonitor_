#pragma once
#include <cstdint>

namespace useractivity{
    void markInput();
    bool hasData();
    uint32_t getLastInputTick();
}
