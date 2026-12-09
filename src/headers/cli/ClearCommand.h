#pragma once
#include "cli/ICommand.h"
#include "storage/ISnapshotRepository.h"

class ClearCommand : public ICommand{
    public:
        ClearCommand(ISnapshotRepository &repository) : repository(repository){}
        int execute(const std::vector<std::string> &args) override;
        std::string description() override;

    private:
        ISnapshotRepository &repository;
};
