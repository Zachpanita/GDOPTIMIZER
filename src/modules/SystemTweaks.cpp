#include <Geode/Geode.hpp>

#include "../core/Config.hpp"
#include "../core/GameState.hpp"
#include "../core/Platform.hpp"
#include "Modules.hpp"

#ifdef GEODE_IS_WINDOWS
#include <timeapi.h>
#pragma comment(lib, "winmm.lib")
#endif

namespace {

// Ajustes del sistema operativo. No tocan el juego.
class SystemTweaks final : public opt::Module {
    bool m_timer = false;
    bool m_priority = false;
#ifdef GEODE_IS_WINDOWS
    DWORD m_origPriority = NORMAL_PRIORITY_CLASS;
#endif

public:
    void onTick(double) override {
        if (opt::gameplayActive()) return;   // nunca cambia a mitad de intento
#ifdef GEODE_IS_WINDOWS
        bool timer = opt::flag("timer-resolution");
        if (timer != m_timer) {
            if (timer) m_timer = timeBeginPeriod(1) == TIMERR_NOERROR;
            else {
                timeEndPeriod(1);
                m_timer = false;
            }
        }

        bool priority = opt::flag("high-priority");
        if (priority != m_priority) {
            auto proc = GetCurrentProcess();
            if (priority) {
                m_origPriority = GetPriorityClass(proc);
                if (m_origPriority == NORMAL_PRIORITY_CLASS) {
                    SetPriorityClass(proc, ABOVE_NORMAL_PRIORITY_CLASS);
                }
            }
            else if (m_origPriority == NORMAL_PRIORITY_CLASS) {
                SetPriorityClass(proc, m_origPriority);
            }
            m_priority = priority;
        }
#endif
    }
};

} // namespace

std::unique_ptr<opt::Module> opt::makeSystemTweaks() {
    return std::make_unique<SystemTweaks>();
}
