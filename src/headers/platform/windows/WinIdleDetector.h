#pragma once
#include "platform/IIdleDetector.h"

class WinIdleDetector : public IIdleDetector{
    public:
        uint32_t getIdleSeconds() override;
};
