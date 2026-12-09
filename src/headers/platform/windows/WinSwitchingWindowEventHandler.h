#pragma once
#include "platform/ISwitchingWindowEventHandler.h"

class WinSwitchingWindowEventHandler : public ISwitchingWindowEventHandler{
    public:
        ~WinSwitchingWindowEventHandler() override;
        bool start() override;
        void stop() override;
        std::string getActiveProcessName() override;
        uint32_t takeSwitchCount() override;
        uint32_t takeOpenedCount() override;
};
