#include <Geode/Geode.hpp>
#include <Geode/modify/CCDirector.hpp>

#include <chrono>

#include "core/Module.hpp"
#include "modules/Modules.hpp"

using namespace geode::prelude;

// OptiBTW by Zachbtw
// Un único hook por frame reparte el trabajo a los módulos. Ninguno toca
// físicas, inputs, hitboxes, velocidad ni lo que se ve dentro de un nivel.

static void registerAllModules() {
    auto& reg = opt::Registry::get();
    reg.add(opt::makeFpsLimiter());
    reg.add(opt::makeSystemTweaks());
    reg.add(opt::makeTextureTrim());
    reg.add(opt::makeFrameProfiler());
    reg.add(opt::makeSessionReport());
    reg.add(opt::makeMenuStats());
    reg.add(opt::makeGpuProbe());
}

class $modify(OptDirector, CCDirector) {
    void drawScene() {
        using clock = std::chrono::steady_clock;
        auto start = clock::now();
        CCDirector::drawScene();
        auto end = clock::now();

        static bool started = false;
        static clock::time_point last;
        if (!started) {
            started = true;
            last = end;
            registerAllModules();
            return;
        }

        std::chrono::duration<double, std::milli> frame = end - last;
        std::chrono::duration<double, std::milli> draw = end - start;
        last = end;
        opt::Registry::get().frame(frame.count(), draw.count());
    }
};
