#pragma once
#include <Geode/Geode.hpp>

namespace opt {

inline cocos2d::CCScene* runningScene() {
    return cocos2d::CCDirector::get()->getRunningScene();
}

inline bool loadingScreenOpen() {
    auto scene = runningScene();
    return scene && scene->getChildByType<LoadingLayer>(0);
}

inline bool pauseMenuOpen() {
    auto scene = runningScene();
    return scene && scene->getChildByType<PauseLayer>(0);
}

inline bool insideLevelOrEditor() {
    return PlayLayer::get() || LevelEditorLayer::get();
}

// Hay un intento en marcha. Mientras sea true, el mod no cambia NADA.
inline bool gameplayActive() {
    return PlayLayer::get() && !pauseMenuOpen();
}

} // namespace opt
