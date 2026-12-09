#pragma once
#include <cstdint>
#include "platform/ITickListener.h"

class IEventLoop{
    public:
        virtual ~IEventLoop() = default;
        virtual void run(uint32_t intervalMs, ITickListener &listener) = 0;
};
