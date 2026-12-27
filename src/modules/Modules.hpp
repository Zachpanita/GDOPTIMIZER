#pragma once
#include "../core/Module.hpp"
#include <memory>

namespace opt {

std::unique_ptr<Module> makeFpsLimiter();
std::unique_ptr<Module> makeSystemTweaks();
std::unique_ptr<Module> makeTextureTrim();
std::unique_ptr<Module> makeFrameProfiler();
std::unique_ptr<Module> makeSessionReport();
std::unique_ptr<Module> makeMenuStats();
std::unique_ptr<Module> makeGpuProbe();

} // namespace opt
