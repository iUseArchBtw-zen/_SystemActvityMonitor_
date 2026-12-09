#pragma once
#include <cstdint>

class IIdleDetector{
    public:
        virtual ~IIdleDetector() = default;
        virtual uint32_t getIdleSeconds() = 0;
};
