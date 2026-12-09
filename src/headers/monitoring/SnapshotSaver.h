#pragma once
#include <cstdint>
#include "platform/ITickListener.h"
#include "storage/ISnapshotRepository.h"
#include "monitoring/SnapshotCollector.h"

class SnapshotSaver : public ITickListener{
    public:
        SnapshotSaver(SnapshotCollector &collector, ISnapshotRepository &repository, uint32_t intervalSec);
        void onTick() override;
        uint64_t getSavedCount();

    private:
        SnapshotCollector &collector;
        ISnapshotRepository &repository;
        uint32_t intervalSec;
        uint64_t savedCount = 0;
};
