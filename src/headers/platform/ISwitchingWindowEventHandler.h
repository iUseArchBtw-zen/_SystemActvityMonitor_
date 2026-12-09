#pragma once
#include <cstdint>
#include <string>

class ISwitchingWindowEventHandler{
    public:
        virtual ~ISwitchingWindowEventHandler() = default;
        virtual bool start() = 0;
        virtual void stop() = 0;
        virtual std::string getActiveProcessName() = 0;
        virtual uint32_t takeSwitchCount() = 0;
        virtual uint32_t takeOpenedCount() = 0;
};
