#pragma once

class ICpuCollector{
    public:
        virtual ~ICpuCollector() = default;
        virtual double getCpu() = 0;
};
