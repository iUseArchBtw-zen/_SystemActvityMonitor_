#pragma once
#include "platform/IKeyboardEventHandler.h"

class WinKeyboardEventHandler : public IKeyboardEventHandler{
    public:
        ~WinKeyboardEventHandler() override;
        bool start() override;
        void stop() override;
        uint32_t takeKeyPressCount() override;
};
