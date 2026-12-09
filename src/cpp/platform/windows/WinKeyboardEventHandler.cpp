#include "platform/windows/WinKeyboardEventHandler.h"
#include "platform/windows/WinUserActivity.h"
#include <windows.h>

namespace{
    HHOOK keyboardHook = nullptr;
    uint32_t keyPressCount = 0;
    bool keyDown[256] = {};

    LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam){
        if (nCode == HC_ACTION){
            KBDLLHOOKSTRUCT *info = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
            DWORD key = info->vkCode & 0xFF;

            bool injected = (info->flags & LLKHF_INJECTED) != 0;

            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN){
                if (!keyDown[key] && !injected){
                    keyDown[key] = true;
                    keyPressCount++;
                    useractivity::markInput();
                }
            }
            if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP){
                keyDown[key] = false;
            }
        }
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }
}

WinKeyboardEventHandler::~WinKeyboardEventHandler(){
    stop();
}

bool WinKeyboardEventHandler::start(){
    if (keyboardHook != nullptr){
        return true;
    }
    keyPressCount = 0;
    for (int i = 0; i < 256; i++){
        keyDown[i] = false;
    }
    useractivity::markInput();
    keyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, GetModuleHandleW(nullptr), 0);
    return keyboardHook != nullptr;
}

void WinKeyboardEventHandler::stop(){
    if (keyboardHook != nullptr){
        UnhookWindowsHookEx(keyboardHook);
        keyboardHook = nullptr;
    }
}

uint32_t WinKeyboardEventHandler::takeKeyPressCount(){
    uint32_t count = keyPressCount;
    keyPressCount = 0;
    return count;
}
