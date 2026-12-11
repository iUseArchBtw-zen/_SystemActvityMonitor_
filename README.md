# System Activity Monitor

Система моніторингу активності комп'ютера — консольний застосунок для Windows 10/11 (x64), який у фоновому режимі збирає навантаження CPU і RAM, натискання клавіш, дії миші, перемикання та відкриття вікон, визначає простій, зберігає дані в локальну базу SQLite і будує звіти.

Курсовий проєкт з дисципліни «Технології розроблення програмного забезпечення», КПІ ім. Ігоря Сікорського, кафедра ІСТ.

## Збирання

Потрібні MinGW-w64 GCC (наприклад, з MSYS2 UCRT64) і CMake 3.20+. У корені проєкту:

```
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

Результат — `build\SystemActivityMonitor.exe`. Програма зібрана статично, додаткові DLL не потрібні.

## Запуск

```
SystemActivityMonitor help                          – перелік команд
SystemActivityMonitor start                         – запуск моніторингу (інтервал 5 с), Ctrl+C – зупинка
SystemActivityMonitor start 1                       – моніторинг з інтервалом 1 с
SystemActivityMonitor status                        – поточні CPU, RAM, активне вікно
SystemActivityMonitor report                        – усі звіти за останню добу
SystemActivityMonitor report browser week           – час у браузері за тиждень
SystemActivityMonitor report all month --out r.txt  – зберегти звіт у файл
SystemActivityMonitor clear 90                      – видалити дані, старші за 90 днів
```

Типи звітів: `all`, `summary`, `browser`, `cpu`, `work`. Періоди: `hour`, `day`, `today`, `week`, `month`, `all`.

База даних `activity.db` створюється автоматично в папці з exe під час першого запуску. Звіт можна будувати в іншому вікні консолі, не зупиняючи моніторинг.

## Структура файлів

Заголовочні файли розміщено в `src/headers`, файли реалізації — у `src/cpp` з такою самою структурою папок.

```
SystemActMonitor/
|-- CMakeLists.txt
|-- README.md
`-- src/
    |-- headers/
    |   |-- Config.h              константи: ім'я бази, інтервал збору, поріг простою
    |   |-- cli/                  ICommand, Invoker, StartCommand, StatusCommand,
    |   |                         ReportCommand, ClearCommand, HelpCommand
    |   |-- monitoring/           IMonitoringService, MonitoringService,
    |   |                         SnapshotSaver, SnapshotCollector
    |   |-- reporting/            IReportingService, ReportingService
    |   |-- storage/              Snapshot, ISnapshotRepository, SqliteRepository
    |   |-- platform/             IMonitorFactory, IEventFactory,
    |   |   |                     ICpuCollector, IRamCollector,
    |   |   |                     IKeyboardEventHandler, IMouseEventHandler,
    |   |   |                     ISwitchingWindowEventHandler,
    |   |   |                     IIdleDetector, IEventLoop, ITickListener
    |   |   `-- windows/          WinMonitorFactory, WinEventFactory,
    |   |                         WinCpuCollector, WinRamCollector,
    |   |                         WinKeyboardEventHandler, WinMouseEventHandler,
    |   |                         WinSwitchingWindowEventHandler,
    |   |                         WinIdleDetector, WinUserActivity, WinEventLoop
    |   `-- utils/                TextUtils, TimeUtils
    |-- cpp/
    |   |-- main.cpp              створення та зв'язування об'єктів, реєстрація команд
    |   `-- cli/, monitoring/, reporting/, storage/, platform/windows/, utils/
    |                             реалізації класів у тих самих папках
    `-- sqlite/                   sqlite3.c, sqlite3.h (SQLite amalgamation)
```
