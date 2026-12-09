#include "storage/SqliteRepository.h"
#include "sqlite3.h"
#include <iostream>

namespace{
    const char *createSql =
        "CREATE TABLE IF NOT EXISTS snapshots ("
        " id              INTEGER PRIMARY KEY AUTOINCREMENT,"
        " ts              INTEGER NOT NULL,"
        " interval_sec    INTEGER NOT NULL,"
        " cpu             REAL    NOT NULL,"
        " ram             REAL    NOT NULL,"
        " key_presses     INTEGER NOT NULL,"
        " mouse_clicks    INTEGER NOT NULL,"
        " mouse_distance  REAL    NOT NULL,"
        " window_switches INTEGER NOT NULL,"
        " windows_opened  INTEGER NOT NULL,"
        " active_process  TEXT    NOT NULL,"
        " idle_seconds    INTEGER NOT NULL,"
        " idle            INTEGER NOT NULL);"
        "CREATE INDEX IF NOT EXISTS idx_snapshots_ts ON snapshots(ts);";

    const char *insertSql =
        "INSERT INTO snapshots (ts, interval_sec, cpu, ram, key_presses, mouse_clicks,"
        " mouse_distance, window_switches, windows_opened, active_process, idle_seconds, idle)"
        " VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

    const char *selectSql =
        "SELECT ts, interval_sec, cpu, ram, key_presses, mouse_clicks, mouse_distance,"
        " window_switches, windows_opened, active_process, idle_seconds, idle"
        " FROM snapshots WHERE ts BETWEEN ? AND ? ORDER BY ts;";

    const char *deleteSql =
        "DELETE FROM snapshots WHERE ts < ?;";
}

SqliteRepository::SqliteRepository(const std::string &path){
    int result = sqlite3_open(path.c_str(), &db);
    if (result != SQLITE_OK){
        std::cout << "Cannot open DB " << path << ": " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        db = nullptr;
        return;
    }

    sqlite3_busy_timeout(db, 3000);
    exec("PRAGMA journal_mode=WAL;");

    if (!exec(createSql)){
        sqlite3_close(db);
        db = nullptr;
        return;
    }

    result = sqlite3_prepare_v2(db, insertSql, -1, &insertStmt, nullptr);
    if (result != SQLITE_OK){
        std::cout << "Prepare insert failed: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        db = nullptr;
    }
}

SqliteRepository::~SqliteRepository(){
    sqlite3_finalize(insertStmt);
    sqlite3_close(db);
}

bool SqliteRepository::isOpen(){
    return db != nullptr;
}

bool SqliteRepository::exec(const char *sql){
    char *errMsg = nullptr;
    int result = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    if (result != SQLITE_OK){
        std::cout << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

bool SqliteRepository::save(const Snapshot &snapshot){
    if (insertStmt == nullptr){
        return false;
    }

    int idle = 0;
    if (snapshot.idle){
        idle = 1;
    }

    sqlite3_reset(insertStmt);
    sqlite3_bind_int64(insertStmt, 1, snapshot.timeStamp);
    sqlite3_bind_int64(insertStmt, 2, snapshot.intervalSec);
    sqlite3_bind_double(insertStmt, 3, snapshot.cpu);
    sqlite3_bind_double(insertStmt, 4, snapshot.ram);
    sqlite3_bind_int64(insertStmt, 5, snapshot.keyPresses);
    sqlite3_bind_int64(insertStmt, 6, snapshot.mouseClicks);
    sqlite3_bind_double(insertStmt, 7, snapshot.mouseDistance);
    sqlite3_bind_int64(insertStmt, 8, snapshot.windowSwitches);
    sqlite3_bind_int64(insertStmt, 9, snapshot.windowsOpened);
    sqlite3_bind_text(insertStmt, 10, snapshot.activeProcess.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(insertStmt, 11, snapshot.idleSeconds);
    sqlite3_bind_int(insertStmt, 12, idle);

    if (sqlite3_step(insertStmt) != SQLITE_DONE){
        std::cout << "Insert failed: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    return true;
}

std::vector<Snapshot> SqliteRepository::findByPeriod(int64_t from, int64_t to){
    std::vector<Snapshot> result;
    if (db == nullptr){
        return result;
    }

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(db, selectSql, -1, &stmt, nullptr) != SQLITE_OK){
        std::cout << "Select failed: " << sqlite3_errmsg(db) << std::endl;
        return result;
    }

    sqlite3_bind_int64(stmt, 1, from);
    sqlite3_bind_int64(stmt, 2, to);

    while (sqlite3_step(stmt) == SQLITE_ROW){
        Snapshot snapshot;
        snapshot.timeStamp = sqlite3_column_int64(stmt, 0);
        snapshot.intervalSec = sqlite3_column_int(stmt, 1);
        snapshot.cpu = sqlite3_column_double(stmt, 2);
        snapshot.ram = sqlite3_column_double(stmt, 3);
        snapshot.keyPresses = sqlite3_column_int(stmt, 4);
        snapshot.mouseClicks = sqlite3_column_int(stmt, 5);
        snapshot.mouseDistance = sqlite3_column_double(stmt, 6);
        snapshot.windowSwitches = sqlite3_column_int(stmt, 7);
        snapshot.windowsOpened = sqlite3_column_int(stmt, 8);

        const unsigned char *process = sqlite3_column_text(stmt, 9);
        if (process != nullptr){
            snapshot.activeProcess = reinterpret_cast<const char*>(process);
        }

        snapshot.idleSeconds = sqlite3_column_int(stmt, 10);
        snapshot.idle = sqlite3_column_int(stmt, 11) == 1;
        result.push_back(snapshot);
    }

    sqlite3_finalize(stmt);
    return result;
}

int SqliteRepository::removeOlderThan(int64_t time){
    if (db == nullptr){
        return -1;
    }

    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(db, deleteSql, -1, &stmt, nullptr) != SQLITE_OK){
        std::cout << "Delete failed: " << sqlite3_errmsg(db) << std::endl;
        return -1;
    }

    sqlite3_bind_int64(stmt, 1, time);

    int removed = -1;
    if (sqlite3_step(stmt) == SQLITE_DONE){
        removed = sqlite3_changes(db);
    }
    else{
        std::cout << "Delete failed: " << sqlite3_errmsg(db) << std::endl;
    }

    sqlite3_finalize(stmt);
    return removed;
}
