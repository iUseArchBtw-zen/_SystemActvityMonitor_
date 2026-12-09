#include "platform/windows/WinMouseEventHandler.h"
#include "platform/windows/WinUserActivity.h"
#include <windows.h>
#include <cmath>

namespace{
    const double kMinActivityDistance = 10.0;

    HHOOK mouseHook = nullptr;
    MouseStats stats;
    bool hasLastPoint = false;
    POINT lastPoint;
    POINT activityPoint;

    double distanceBetween(POINT a, POINT b){
        double dx = a.x - b.x;
        double dy = a.y - b.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam){
        if (nCode == HC_ACTION){
            MSLLHOOKSTRUCT *mouse = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);

            bool injected = (mouse->flags & LLMHF_INJECTED) != 0;

            if (wParam == WM_MOUSEMOVE && !injected){
                if (hasLastPoint){
                    stats.distance += distanceBetween(mouse->pt, lastPoint);
                    if (distanceBetween(mouse->pt, activityPoint) >= kMinActivityDistance){
                        activityPoint = mouse->pt;
                        useractivity::markInput();
                    }
                }
                else{
                    activityPoint = mouse->pt;
                }
                lastPoint = mouse->pt;
                hasLastPoint = true;
            }

            if (!injected && (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN ||
                              wParam == WM_MBUTTONDOWN || wParam == WM_XBUTTONDOWN)){
                stats.clicks++;
                useractivity::markInput();
            }

            if (!injected && (wParam == WM_MOUSEWHEEL || wParam == WM_MOUSEHWHEEL)){
                useractivity::markInput();
            }
        }
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }
}

WinMouseEventHandler::~WinMouseEventHandler(){
    stop();
}

bool WinMouseEventHandler::start(){
    if (mouseHook != nullptr){
        return true;
    }
    stats = MouseStats();
    hasLastPoint = false;
    mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, GetModuleHandleW(nullptr), 0);
    return mouseHook != nullptr;
}

void WinMouseEventHandler::stop(){
    if (mouseHook != nullptr){
        UnhookWindowsHookEx(mouseHook);
        mouseHook = nullptr;
    }
}

MouseStats WinMouseEventHandler::takeStats(){
    MouseStats result = stats;
    stats = MouseStats();
    return result;
}
