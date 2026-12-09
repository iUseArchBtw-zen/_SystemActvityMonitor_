#pragma once
#include <cstdint>
#include <string>
#include <vector>

class IReportingService{
    public:
        virtual ~IReportingService() = default;
        virtual std::vector<std::string> reportTypes() = 0;
        virtual bool buildReport(const std::string &type, int64_t from, int64_t to) = 0;
};
