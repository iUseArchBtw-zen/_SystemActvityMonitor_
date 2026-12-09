#pragma once
#include <cstdint>

struct MouseStats{
    uint32_t clicks = 0;
    double distance = 0.0;
};

class IMouseEventHandler{
    public:
        virtual ~IMouseEventHandler() = default;
        virtual bool start() = 0;
        virtual void stop() = 0;
        virtual MouseStats takeStats() = 0;
};
