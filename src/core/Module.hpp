#pragma once
#include <memory>
#include <vector>

namespace opt {

// Cada función es un módulo independiente con su interruptor en mod.json.
// Para añadir uno: crea la clase en src/modules/, declara su fábrica en
// Modules.hpp, regístrala en main.cpp y añade sus ajustes en mod.json.
class Module {
public:
    virtual ~Module() = default;

    // Unas 4 veces por segundo (tiempo real, no le afectan los time warps).
    virtual void onTick(double dt) {}

    // Una vez por frame. Tiene que ser trivial.
    // frameMs = tiempo desde el frame anterior; drawMs = duración de drawScene.
    virtual void onFrame(double frameMs, double drawMs) {}
};

class Registry {
public:
    static Registry& get() {
        static Registry instance;
        return instance;
    }

    void add(std::unique_ptr<Module> module) {
        m_modules.push_back(std::move(module));
    }

    void frame(double frameMs, double drawMs) {
        for (auto& m : m_modules) m->onFrame(frameMs, drawMs);

        m_acc += frameMs / 1000.0;
        if (m_acc >= 0.25) {
            for (auto& m : m_modules) m->onTick(m_acc);
            m_acc = 0.0;
        }
    }

private:
    std::vector<std::unique_ptr<Module>> m_modules;
    double m_acc = 0.0;
};

} // namespace opt
