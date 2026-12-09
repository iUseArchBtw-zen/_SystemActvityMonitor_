#pragma once
#include <cstdint>
#include "monitoring/IMonitoringService.h"
#include "platform/IMonitorFactory.h"
#include "platform/IEventFactory.h"
#include "storage/ISnapshotRepository.h"

class MonitoringService : public IMonitoringService{
    public:
        MonitoringService(IMonitorFactory &monitorFactory, IEventFactory &eventFactory,
                          ISnapshotRepository &repository, uint32_t idleThresholdSec);
        int run(uint32_t intervalSec) override;

    private:
        IMonitorFactory &monitorFactory;
        IEventFactory &eventFactory;
        ISnapshotRepository &repository;
        uint32_t idleThresholdSec;
};
