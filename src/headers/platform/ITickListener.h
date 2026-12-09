#pragma once

class ITickListener{
    public:
        virtual ~ITickListener() = default;
        virtual void onTick() = 0;
};
