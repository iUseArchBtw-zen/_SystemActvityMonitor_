#pragma once
#include <cstdint>
#include <vector>
#include "storage/Snapshot.h"

class ISnapshotRepository{
    public:
        virtual ~ISnapshotRepository() = default;
        virtual bool save(const Snapshot &snapshot) = 0;
        virtual std::vector<Snapshot> findByPeriod(int64_t from, int64_t to) = 0;
        virtual int removeOlderThan(int64_t time) = 0;
};
