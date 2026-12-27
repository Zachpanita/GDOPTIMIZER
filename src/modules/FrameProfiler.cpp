#include <Geode/Geode.hpp>
#include <Geode/modify/CCSpriteBatchNode.hpp>

#include <algorithm>
#include <cstdint>

#include "../core/Config.hpp"
#include "Modules.hpp"

using namespace geode::prelude;

// Profiler de render. SOLO MIDE y escribe en el log.
namespace {

bool g_profile = false;
uint64_t g_batches = 0;
uint64_t g_quads = 0;

class FrameProfiler final : public opt::Module {
    double m_time = 0.0;
    uint64_t m_frames = 0;
    double m_drawMs = 0.0;
    double m_worstMs = 0.0;

    void reset() {
        m_time = m_drawMs = m_worstMs = 0.0;
        m_frames = g_batches = g_quads = 0;
    }

public:
    void onFrame(double, double drawMs) override {
        if (!g_profile) return;
        m_frames++;
        m_drawMs += drawMs;
        m_worstMs = std::max(m_worstMs, drawMs);
    }

    void onTick(double dt) override {
        bool enabled = opt::flag("profiler-enabled");
        if (enabled != g_profile) {
            g_profile = enabled;
            this->reset();
            return;
        }
        if (!g_profile) return;

        m_time += dt;
        if (m_time < static_cast<double>(opt::num("profiler-interval"))) return;

        if (m_frames > 0) {
            double n = static_cast<double>(m_frames);
            log::info(
                "[Profiler] FPS {:.0f} | batches/frame {:.1f} | quads/frame {:.0f} | "
                "drawScene medio {:.2f} ms | peor {:.2f} ms",
                n / m_time, static_cast<double>(g_batches) / n,
                static_cast<double>(g_quads) / n, m_drawMs / n, m_worstMs
            );
        }
        this->reset();
    }
};

} // namespace

std::unique_ptr<opt::Module> opt::makeFrameProfiler() {
    return std::make_unique<FrameProfiler>();
}

class $modify(ProfBatchNode, CCSpriteBatchNode) {
    void draw() {
        if (g_profile) {
            g_batches++;
            if (auto atlas = this->getTextureAtlas()) g_quads += atlas->getTotalQuads();
        }
        CCSpriteBatchNode::draw();
    }
};
