#pragma once
#include <string>
#include "storage/ISnapshotRepository.h"

struct sqlite3;
struct sqlite3_stmt;

class SqliteRepository : public ISnapshotRepository{
    public:
        SqliteRepository(const std::string &path);
        ~SqliteRepository() override;

        bool isOpen();
        bool save(const Snapshot &snapshot) override;
        std::vector<Snapshot> findByPeriod(int64_t from, int64_t to) override;
        int removeOlderThan(int64_t time) override;

    private:
        bool exec(const char *sql);

        sqlite3 *db = nullptr;
        sqlite3_stmt *insertStmt = nullptr;
};
