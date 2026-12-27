#include <Geode/Geode.hpp>

#include <cstdint>

#include "../core/Config.hpp"
#include "../core/GameState.hpp"
#include "../core/Platform.hpp"
#include "Modules.hpp"

#ifdef GEODE_IS_WINDOWS
#include <Psapi.h>
#pragma comment(lib, "psapi.lib")
#endif

using namespace geode::prelude;

namespace {

// Contador de FPS y memoria, SOLO en menús.
class MenuStats final : public opt::Module {
    uint64_t m_frames = 0;
    double m_time = 0.0;

public:
    void onFrame(double, double) override { m_frames++; }

    void onTick(double dt) override {
        m_time += dt;
        if (m_time < 1.0) return;
        double fps = static_cast<double>(m_frames) / m_time;
        m_frames = 0;
        m_time = 0.0;

        auto scene = opt::runningScene();
        if (!scene || typeinfo_cast<CCTransitionScene*>(scene)) return;

        std::string id { "menu-stats"_spr };
        auto label = typeinfo_cast<CCLabelBMFont*>(scene->getChildByID(id));
        bool show = opt::flag("menu-stats")
            && !opt::insideLevelOrEditor() && !opt::loadingScreenOpen();

        if (!show) {
            if (label) label->removeFromParent();
            return;
        }
        if (!label) {
            label = CCLabelBMFont::create("", "bigFont.fnt");
            label->setID(id);
            label->setScale(0.3f);
            label->setOpacity(160);
            label->setAnchorPoint({ 0.f, 0.f });
            label->setPosition({ 4.f, 4.f });
            scene->addChild(label, 1000);
        }

        auto text = fmt::format("{:.0f} FPS", fps);
#ifdef GEODE_IS_WINDOWS
        PROCESS_MEMORY_COUNTERS mem {};
        if (GetProcessMemoryInfo(GetCurrentProcess(), &mem, sizeof(mem))) {
            text += fmt::format(" | {} MB", mem.WorkingSetSize / (1024 * 1024));
        }
#endif
        label->setString(text.c_str());
    }
};

} // namespace

std::unique_ptr<opt::Module> opt::makeMenuStats() {
    return std::make_unique<MenuStats>();
}
