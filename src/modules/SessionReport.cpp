#include <Geode/Geode.hpp>

#include <algorithm>
#include <cstdint>

#include "../core/Config.hpp"
#include "../core/GameState.hpp"
#include "Modules.hpp"

using namespace geode::prelude;

namespace {

// Mide los tirones durante el nivel y los enseña DESPUÉS de salir.
class SessionReport final : public opt::Module {
    bool m_enabled = false;
    bool m_wasActive = false;
    uint64_t m_frames = 0;
    uint64_t m_stutters = 0;
    double m_totalMs = 0.0;
    double m_worstMs = 0.0;
    double m_threshold = 25.0;

public:
    void onFrame(double frameMs, double) override {
        if (!m_enabled) return;
        bool active = opt::gameplayActive();
        // el primer frame tras entrar o reanudar no cuenta
        if (active && m_wasActive) {
            m_frames++;
            m_totalMs += frameMs;
            m_worstMs = std::max(m_worstMs, frameMs);
            if (frameMs > m_threshold) m_stutters++;
        }
        m_wasActive = active;
    }

    void onTick(double) override {
        m_enabled = opt::flag("report-enabled");
        m_threshold = static_cast<double>(opt::num("report-threshold"));
        if (PlayLayer::get() || m_frames == 0) return;

        auto text = fmt::format(
            "FPS medio {:.0f} | tirones {} | peor frame {:.1f} ms",
            1000.0 * static_cast<double>(m_frames) / std::max(m_totalMs, 1.0),
            m_stutters, m_worstMs
        );
        log::info("[Informe] {}", text);
        if (opt::flag("report-notification")) {
            Notification::create(text, NotificationIcon::Info)->show();
        }
        m_frames = m_stutters = 0;
        m_totalMs = m_worstMs = 0.0;
    }
};

} // namespace

std::unique_ptr<opt::Module> opt::makeSessionReport() {
    return std::make_unique<SessionReport>();
}
