#include <Geode/Geode.hpp>
#include <algorithm>
#include <cmath>

#include "../core/Config.hpp"
#include "../core/GameState.hpp"
#include "../core/Platform.hpp"
#include "Modules.hpp"

using namespace geode::prelude;

namespace {

class FpsLimiter final : public opt::Module {
    double m_orig = 0.0;   // intervalo original del juego
    double m_last = 0.0;   // último intervalo que puse yo
    bool m_applied = false;

    // 0 = no limitar; si no, segundos por frame.
    double wantedInterval() {
        if (!opt::flag("fps-limiter-enabled")) return 0.0;
        if (opt::loadingScreenOpen() || opt::gameplayActive()) return 0.0;

        double want = 0.0;
        auto consider = [&](char const* key) {
            auto fps = std::max<int64_t>(opt::num(key), 1);
            want = std::max(want, 1.0 / static_cast<double>(fps));
        };

        if (opt::flag("pause-limit-enabled") && opt::pauseMenuOpen()) consider("pause-fps");
        if (!opt::insideLevelOrEditor()) {
            if (opt::flag("menu-limit-enabled")) consider("menu-fps");
            if (opt::flag("idle-limit-enabled")
                && opt::idleSeconds() >= static_cast<double>(opt::num("idle-seconds"))) {
                consider("idle-fps");
            }
        }
        if (opt::flag("bg-limit-enabled") && !opt::windowHasFocus()) consider("bg-fps");
        return want;
    }

    void update() {
        auto dir = CCDirector::get();
        double cur = dir->getAnimationInterval();
        double want = this->wantedInterval();

        if (want > 0.0) {
            if (!m_applied) {
                m_orig = cur;
                m_applied = true;
            }
            else if (std::fabs(cur - m_last) > 1e-6) {
                m_orig = cur;   // el juego u otro mod cambió el FPS
            }
            double target = std::max(want, m_orig);   // nunca subimos los FPS
            if (std::fabs(target - cur) > 1e-6) dir->setAnimationInterval(target);
            m_last = target;
        }
        else if (m_applied) {
            if (std::fabs(cur - m_last) < 1e-6) dir->setAnimationInterval(m_orig);
            m_applied = false;
        }
    }

public:
    void onTick(double) override { this->update(); }

    // Con un límite puesto se revisa cada frame, para quitarlo nada más
    // reanudar o entrar a un nivel.
    void onFrame(double, double) override {
        if (m_applied) this->update();
    }
};

} // namespace

std::unique_ptr<opt::Module> opt::makeFpsLimiter() {
    return std::make_unique<FpsLimiter>();
}
