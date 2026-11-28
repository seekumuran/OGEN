#pragma once
// Sample browser for the OGEN sample scenes (examples/samples): a side panel listing the samples
// with their captions, and a "Samples" menu. Used by the OgenSamples executable on top of the editor.
namespace Ogen { struct GameContext; class SceneManager; }

namespace Samples {
    void RegisterAll(Ogen::SceneManager& scenes);   // Sandbox, PhysicsTower, FieldLab, lessons, P9 scenes
    void RegisterAllMaterials();                        // IGame::OnStart (needs the renderer)
    void BrowserPanel(Ogen::GameContext& ctx);       // Editor::AppConfig::sidePanel
    void SamplesMenu(Ogen::GameContext& ctx);        // Editor::AppConfig::menus
}
