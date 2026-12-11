cmake_minimum_required(VERSION 3.20)

project(SystemActivityMonitor LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SystemActivityMonitor)

target_sources(SystemActivityMonitor PRIVATE
    src/cpp/main.cpp

    src/cpp/cli/Invoker.cpp
    src/cpp/cli/StartCommand.cpp
    src/cpp/cli/StatusCommand.cpp
    src/cpp/cli/ReportCommand.cpp
    src/cpp/cli/ClearCommand.cpp
    src/cpp/cli/HelpCommand.cpp

    src/cpp/monitoring/MonitoringService.cpp
    src/cpp/monitoring/SnapshotSaver.cpp
    src/cpp/monitoring/SnapshotCollector.cpp

    src/cpp/reporting/ReportingService.cpp

    src/cpp/storage/SqliteRepository.cpp

    src/cpp/platform/windows/WinMonitorFactory.cpp
    src/cpp/platform/windows/WinEventFactory.cpp
    src/cpp/platform/windows/WinCpuCollector.cpp
    src/cpp/platform/windows/WinRamCollector.cpp
    src/cpp/platform/windows/WinKeyboardEventHandler.cpp
    src/cpp/platform/windows/WinMouseEventHandler.cpp
    src/cpp/platform/windows/WinSwitchingWindowEventHandler.cpp
    src/cpp/platform/windows/WinIdleDetector.cpp
    src/cpp/platform/windows/WinUserActivity.cpp
    src/cpp/platform/windows/WinEventLoop.cpp

    src/cpp/utils/TextUtils.cpp
    src/cpp/utils/TimeUtils.cpp

    src/sqlite/sqlite3.c
)

target_include_directories(SystemActivityMonitor PRIVATE
    src/headers
    src/sqlite
)

target_compile_definitions(SystemActivityMonitor PRIVATE _WIN32_WINNT=0x0601 NOMINMAX)

if(MINGW)
    target_link_options(SystemActivityMonitor PRIVATE -static)
endif()
