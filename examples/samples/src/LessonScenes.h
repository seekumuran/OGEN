#pragma once
// Lesson scenes of the OGEN samples (each one shows one engine topic).
//   Rotors     the same rotation as Euler angles, a quaternion and a geometric-algebra rotor
//   Orbits     explicit Euler vs RK4 on a Kepler orbit (energy drift, trails)
//   PBR        roughness x metallic sphere grid under key / rim / point lights
//   Fountain   particle emitter (rate, lifetime, cone) whose particles push dynamic crates (two-way coupling)
#include "Ogen/Scene/Scene.h"

#include <glm/vec3.hpp>

#include <vector>

namespace Ogen { class SceneManager; }

namespace Samples {
    class RotorsScene : public Ogen::Scene {
    public:
        RotorsScene() : Scene("Rotors") {}
        void OnEnter(Ogen::GameContext& ctx) override;
        void Update(Ogen::GameContext& ctx, float dt) override;
        void DrawUI(Ogen::GameContext& ctx) override;
        float maxDeviationDegrees = 0.0f;   // between the three representations (should be ~0)
    private:
        float m_time = 0.0f;
    };

    class OrbitsScene : public Ogen::Scene {
    public:
        OrbitsScene() : Scene("Orbits") {}
        void OnEnter(Ogen::GameContext& ctx) override;
        void FixedUpdate(Ogen::GameContext& ctx, float dt) override;
        void Update(Ogen::GameContext& ctx, float dt) override;
        void DrawUI(Ogen::GameContext& ctx) override;
        double eulerEnergyDrift = 0.0, rk4EnergyDrift = 0.0;   // relative to the initial energy
        float timeScale = 4.0f;
    private:
        struct Body { glm::dvec3 r{ 0.0 }, v{ 0.0 }; std::vector<glm::vec3> trail; };
        Body m_euler, m_rk4;
        double m_energy0 = 0.0;
    };

    class PbrScene : public Ogen::Scene {
    public:
        PbrScene() : Scene("PBR") {}
        void OnEnter(Ogen::GameContext& ctx) override;
        void DrawUI(Ogen::GameContext& ctx) override;
    };

    class FountainScene : public Ogen::Scene {
    public:
        FountainScene() : Scene("Fountain") {}
        void OnEnter(Ogen::GameContext& ctx) override;
        void DrawUI(Ogen::GameContext& ctx) override;
    };

    void RegisterLessonScenes(Ogen::SceneManager& scenes);
    void RegisterLessonMaterials();
}
