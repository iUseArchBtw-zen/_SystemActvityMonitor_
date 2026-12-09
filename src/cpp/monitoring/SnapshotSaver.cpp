#include "monitoring/SnapshotSaver.h"
#include <iostream>
#include "utils/TextUtils.h"
#include "utils/TimeUtils.h"

SnapshotSaver::SnapshotSaver(SnapshotCollector &collector, ISnapshotRepository &repository, uint32_t intervalSec)
    : collector(collector), repository(repository), intervalSec(intervalSec){}

void SnapshotSaver::onTick(){
    Snapshot snapshot = collector.collect(intervalSec);
    if (repository.save(snapshot)){
        savedCount++;
    }

    std::cout << "[" << timeutils::formatTime(snapshot.timeStamp) << "] "
              << "CPU " << textutils::formatPercent(snapshot.cpu)
              << " | RAM " << textutils::formatPercent(snapshot.ram)
              << " | " << snapshot.activeProcess
              << " | клавіш " << snapshot.keyPresses
              << " | кліків " << snapshot.mouseClicks
              << " | без введення " << snapshot.idleSeconds << " с";
    if (snapshot.idle){
        std::cout << " | ПРОСТІЙ";
    }
    std::cout << std::endl;
}

uint64_t SnapshotSaver::getSavedCount(){
    return savedCount;
}
