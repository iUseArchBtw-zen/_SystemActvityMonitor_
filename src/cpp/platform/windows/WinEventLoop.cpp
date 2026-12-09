#include "platform/windows/WinEventLoop.h"
#include <windows.h>

namespace{
    DWORD loopThreadId = 0;

    BOOL WINAPI ConsoleCtrlHandler(DWORD ctrlType){
        if (loopThreadId != 0){
            PostThreadMessageW(loopThreadId, WM_QUIT, 0, 0);
        }
        if (ctrlType == CTRL_CLOSE_EVENT){
            Sleep(2000);
        }
        return TRUE;
    }
}

void WinEventLoop::run(uint32_t intervalMs, ITickListener &listener){
    loopThreadId = GetCurrentThreadId();
    SetConsoleCtrlHandler(ConsoleCtrlHandler, TRUE);
    UINT_PTR timerId = SetTimer(nullptr, 0, intervalMs, nullptr);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0){
        if (msg.message == WM_TIMER && msg.wParam == timerId){
            listener.onTick();
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    KillTimer(nullptr, timerId);
    SetConsoleCtrlHandler(ConsoleCtrlHandler, FALSE);
    loopThreadId = 0;
}
