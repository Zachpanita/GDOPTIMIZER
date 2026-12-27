#include <Geode/Geode.hpp>

#include "../core/Config.hpp"
#include "Modules.hpp"

using namespace geode::prelude;

namespace {

// Al salir de un nivel libera las texturas que solo retiene la caché.
class TextureTrim final : public opt::Module {
    bool m_hadPlayLayer = false;

public:
    void onTick(double) override {
        bool hasPlay = PlayLayer::get() != nullptr;
        if (m_hadPlayLayer && !hasPlay && opt::flag("trim-textures")) {
            CCTextureCache::sharedTextureCache()->removeUnusedTextures();
        }
        m_hadPlayLayer = hasPlay;
    }
};

} // namespace

std::unique_ptr<opt::Module> opt::makeTextureTrim() {
    return std::make_unique<TextureTrim>();
}
