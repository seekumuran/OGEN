#pragma once
// Editor-private state and panel functions shared by Editor.cpp, EditorPanels.cpp and EditorViewport.cpp.
#include "Editor.h"

#include "Ogen/Scene/Scene.h"

#include <glm/mat4x4.hpp>

#include <imgui.h>

#include <string>

namespace Ogen { struct GameContext; }

namespace Editor::Internal {
    struct Layout {
        float scale = 1.0f;
        float menuBar = 0.0f, toolBar = 0.0f;
        float left = 330.0f, right = 340.0f, bottom = 220.0f;   // column widths / dock height (pixels; scaled on first use)
        bool scaled = false;
        float leftSplit = 0.46f;                                 // hierarchy share of the left column
        ImVec2 display{ 0.0f, 0.0f };
        glm::vec4 viewport{ 0.0f };                             // x, y (top-left), w, h
    };
    Layout& GetLayout();

    WorkspaceExtension* Workspace(Ogen::GameContext& ctx);
    Ogen::Entity Selected(Ogen::Scene& scene);

    // Colours of the console identity (from Ogen/UI/RetroDeck.h).
    ImVec4 Amber();
    ImVec4 Phosphor();
    ImVec4 Muted();

    // ---- panels (EditorPanels.cpp)
    void HierarchyPanel(Ogen::GameContext& ctx, Ogen::Scene& scene, float x, float y, float w, float h);
    void InspectorPanel(Ogen::GameContext& ctx, Ogen::Scene& scene, float x, float y, float w, float h);
    void SettingsPanelContents(Ogen::GameContext& ctx, Ogen::Scene* scene);
    void BottomDock(Ogen::GameContext& ctx, Ogen::Scene* scene, float x, float y, float w, float h);
    void NoteEdit();                    // marks the scene as edited (unsaved changes)
    void SetOutputTab(int tab);         // 0 console, 1 telemetry, 2 timeline
    void ResetPanelState();             // on scene change (euler cache, filters)
    void RequestDelete(Ogen::Entity e);   // confirmation popup
    void DrawDeleteConfirmation(Ogen::Scene& scene);
    void CreateMenuItems(Ogen::GameContext& ctx, Ogen::Scene& scene, Ogen::Entity parent);

    // ---- viewport (EditorViewport.cpp)
    void ApplyViewportLayout(Ogen::GameContext& ctx, Ogen::Scene& scene, bool panels);
    void DrawGizmo(Ogen::GameContext& ctx, Ogen::Scene& scene);
    void HandleViewportClick(Ogen::GameContext& ctx, Ogen::Scene& scene);
    void DrawViewportLabels(Ogen::Scene& scene);
    void FrameSelected(Ogen::GameContext& ctx, Ogen::Scene& scene);
    bool MouseInViewport();
    // The primary camera's view / projection and its pixel rect (top-left origin), as the renderer uses them.
    bool CameraMatrices(Ogen::Scene& scene, glm::mat4& view, glm::mat4& projection, glm::vec4& rect, bool* orthographic = nullptr);
    int& GizmoOperation();              // ImGuizmo::OPERATION
    int& GizmoMode();                   // ImGuizmo::MODE

    // ---- asset browser (EditorAssets.cpp)
    void AssetBrowser(Ogen::GameContext& ctx, Ogen::Scene* scene);
    size_t MissingAssetCount();
    void OpenImportDialog();            // File > Import asset... (Editor.cpp file dialog)
    const std::string& BrowserFolder();

    // ---- CAD parts (EditorCad.cpp)
    void CadSync(Ogen::GameContext& ctx, Ogen::Scene& scene);           // regenerate changed parts (every frame)
    void CadInspector(Ogen::GameContext& ctx, Ogen::Scene& scene, Ogen::Entity e);
    void CadViewport(Ogen::GameContext& ctx, Ogen::Scene& scene);       // sketch editor / picking overlay
    bool CadBlocksGizmo();              // sketch editing or picking: no gizmo, no entity picking
    void CadReset();                    // scene replaced: forget parts and their meshes
    bool CadBounds(Ogen::Entity e, glm::vec3& lo, glm::vec3& hi);           // world bounds of a built part
    std::string StarterCadDocument();   // parameters width / length / depth, a dimensioned sketch, an extrude

    // ---- history + play mode (EditorHistory.cpp)
    bool IsEditorEntity(const Ogen::Entity& e);   // the 4-way view cameras (not part of the document)
    void HistoryNoteEdit();
    void HistoryReset(Ogen::GameContext& ctx);    // new scene / file: empty history, fresh baseline
    void HistoryBeginFrame(Ogen::GameContext& ctx);
    void HistoryEndFrame(Ogen::GameContext& ctx);
    double HistoryCaptureMs();
}
