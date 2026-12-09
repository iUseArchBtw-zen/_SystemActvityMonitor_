#pragma once
#include <string>
#include <vector>
#include "reporting/IReportingService.h"
#include "storage/ISnapshotRepository.h"

class ReportingService : public IReportingService{
    public:
        ReportingService(ISnapshotRepository &repository);
        std::vector<std::string> reportTypes() override;
        bool buildReport(const std::string &type, int64_t from, int64_t to) override;

    private:
        void printSummary(const std::vector<Snapshot> &rows);
        void printBrowserTime(const std::vector<Snapshot> &rows);
        void printCpuByHour(const std::vector<Snapshot> &rows);
        void printWorkTime(const std::vector<Snapshot> &rows);

        ISnapshotRepository &repository;
};
