#pragma once
#include <Geode/Geode.hpp>
#include <cstdint>

#ifdef GEODE_IS_WINDOWS
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#endif

namespace opt {

inline bool windowHasFocus() {
#ifdef GEODE_IS_WINDOWS
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    return pid == GetCurrentProcessId();
#else
    return true;
#endif
}

// Segundos sin teclado ni ratón (los mandos no cuentan).
inline double idleSeconds() {
#ifdef GEODE_IS_WINDOWS
    LASTINPUTINFO info { sizeof(LASTINPUTINFO), 0 };
    if (!GetLastInputInfo(&info)) return 0.0;
    return static_cast<double>(GetTickCount() - info.dwTime) / 1000.0;
#else
    return 0.0;
#endif
}

} // namespace opt
