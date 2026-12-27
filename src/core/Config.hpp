#pragma once
#include <Geode/Geode.hpp>

namespace opt {

// Acceso a los ajustes definidos en mod.json.
// Se leen en onTick; por frame solo mientras hay un límite de FPS puesto.
inline bool flag(char const* key) {
    return geode::Mod::get()->getSettingValue<bool>(key);
}

inline int64_t num(char const* key) {
    return geode::Mod::get()->getSettingValue<int64_t>(key);
}

} // namespace opt
