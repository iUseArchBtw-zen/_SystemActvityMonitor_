#pragma once
#include <cstdint>

class IKeyboardEventHandler{
    public:
        virtual ~IKeyboardEventHandler() = default;
        virtual bool start() = 0;
        virtual void stop() = 0;
        virtual uint32_t takeKeyPressCount() = 0;
};
