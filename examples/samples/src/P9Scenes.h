#pragma once
// P9 classroom scenes.
//   Animation  glTF 2.0 walker (assets/models/walker.glb): dual-quaternion vs linear blend skinning
//              side by side, a cubic-spline clip, and a Catmull-Rom camera fly-through
//   VFX        HDR bloom, SSAO, motion trails + orbit paths, a raycast plasma beam, projected decals
//   Terrain    fBm heightmap terrain (splatmap, height-field collision), instanced foliage, a
//              navigation grid with an 8-agent crowd crossing, and a Doppler-shifted spatial drone
//   Joints     hinge door (limits), motorised windmill, ball-socket chain, prismatic elevator,
//              spring-damper bob, all driven or reacting through Lua scripts
#include "Ogen/Scene/Scene.h"

#include <glm/vec3.hpp>

#include <string>

namespace Ogen { class SceneManager; }

namespace Samples {
    class AnimationScene : public Ogen::Scene {
    public:
        AnimationScene() : Scene("Animation") {}
        void OnEnter(Ogen::GameContext& ctx) override;
        void Update(Ogen::GameContext& ctx, float dt) override;
        void DrawUI(Ogen::GameContext& ctx) override;
        bool cameraPathAttached = false;
    };

    class VfxScene : public Ogen::Scene {
    public:
        VfxScene() : Scene("VFX") {}
        void OnEnter(Ogen::GameContext& ctx) override;
        void Update(Ogen::GameContext& ctx, float dt) override;
        void DrawUI(Ogen::GameContext& ctx) override;
    private:
        float m_time = 0.0f;
    };

    class TerrainScene : public Ogen::Scene {
    public:
        TerrainScene() : Scene("Terrain") {}
        void OnEnter(Ogen::GameContext& ctx) override;
        void Update(Ogen::GameContext& ctx, float dt) override;
        void DrawUI(Ogen::GameContext& ctx) override;
        uint32_t crossings = 0;          // agent arrivals (targets swap on arrival)
    private:
        float m_time = 0.0f;
    };

    class JointsScene : public Ogen::Scene {
    public:
        JointsScene() : Scene("Joints") {}
        void OnEnter(Ogen::GameContext& ctx) override;
        void DrawUI(Ogen::GameContext& ctx) override;
    };

    void RegisterP9Scenes(Ogen::SceneManager& scenes);
    void RegisterP9Materials();

    // Sample caption: shown in the sample browser panel while the editor panels are visible (no
    // bitmap text behind them), else as overlay text at the bottom of the window.
    void ShowCaption(const std::string& line1, const std::string& line2);
    const std::string& CaptionLine1();
    const std::string& CaptionLine2();
    void ClearCaption();
}
