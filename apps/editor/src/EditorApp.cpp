#include "EditorApp.h"

#include "Ogen/Assets/Assets.h"
#include "Ogen/Core/Log.h"
#include "Ogen/Framework/GameContext.h"
#include "Ogen/Render/Renderer.h"

#include <cstdlib>
#include <iostream>

namespace Editor {
    namespace {
        void Usage(const char* program, bool autotest) {
            std::cerr << "Usage: " << program << " [--scene <name>] [--open <scene file>] [--fullscreen] [--run-dir <dir>] [--max-frames <n>]\n"
                      << "       [--deterministic] [--steps-per-frame <n>] [--headless | --hidden]\n"
                      << "       [--export-dir <dir> [--export-frames] [--export-data] [--export-vision] [--export-every <n>]]\n"
                      << "       [--gl41] [--quality low|medium|high] [--no-ui] [--hot-reload [dir]] [--assets <dir>] [--project <dir>] [--pai [--pai-write] [--pai-simulate]]" << (autotest ? " [--autotest]" : "") << "\n"
                      << "  --gl41       force the OpenGL 4.1 feature tier (CPU culling + CPU compute; the macOS path)\n"
                      << "  --quality    scalability preset (low = reduced internal resolution + FSR 1, for integrated GPUs)\n"
                      << "  --no-ui      no editor panels (the viewport only)\n";
        }
    }

    int ParseCommandLine(int argc, char** argv, const char* program, Launch& out, bool allowAutotest) {
        Ogen::AppOptions& o = out.app;
        for (int i = 1; i < argc; ++i) {
            const std::string arg = argv[i];
            const bool hasValue = i + 1 < argc;
            if (arg == "--help" || arg == "-h") { Usage(program, allowAutotest); return -1; }
            else if (arg == "--autotest" && allowAutotest) { out.autotest = true; o.maxFrames = 20000; }
            else if (arg == "--fullscreen") o.fullscreen = true;
            else if (arg == "--scene" && hasValue) o.initialScene = argv[++i];
            else if (arg == "--open" && hasValue) out.open = argv[++i];
            else if (arg == "--run-dir" && hasValue) o.runDirectory = argv[++i];
            else if (arg == "--max-frames" && hasValue) o.maxFrames = std::strtoull(argv[++i], nullptr, 10);
            else if (arg == "--deterministic") o.deterministic = true;
            else if (arg == "--steps-per-frame" && hasValue) o.stepsPerFrame = std::atoi(argv[++i]);
            else if (arg == "--headless") o.headless = true;
            else if (arg == "--hidden") o.hiddenWindow = true;
            else if (arg == "--export-dir" && hasValue) o.exportDirectory = argv[++i];
            else if (arg == "--export-frames") o.exportFrames = true;
            else if (arg == "--export-data") o.exportData = true;
            else if (arg == "--export-vision") o.exportVision = true;
            else if (arg == "--export-every" && hasValue) o.exportEvery = std::atoi(argv[++i]);
            else if (arg == "--gl41") o.maxGLVersion = 41;
            else if (arg == "--no-ui" || arg == "--no-studio") out.ui = false;
            else if (arg == "--project" && hasValue) out.project = argv[++i];
            else if (arg == "--pai") out.pai = true;
            else if (arg == "--pai-write") out.pai = out.paiWrite = true;
            else if (arg == "--pai-simulate") out.pai = out.paiSimulate = true;
            else if (arg == "--assets" && hasValue) {
                const char* dir = argv[++i];
                if (!AddAssetDirectory(dir)) { std::cerr << "Asset folder '" << dir << "' not found\n"; return 64; }
            }
            else if (arg == "--hot-reload") o.shaderHotReloadDirectory = (hasValue && argv[i + 1][0] != '-') ? argv[++i] : "engine/shaders";
            else if (arg == "--quality" && hasValue) {
                const std::string q = argv[++i];
                out.quality = q == "low" ? 0 : q == "medium" ? 1 : q == "high" ? 2 : -1;
                if (out.quality < 0) { Usage(program, allowAutotest); return 64; }
            }
            else {
                std::cerr << "Unknown argument '" << arg << "'\n";
                Usage(program, allowAutotest);
                return 64;
            }
        }
        if (out.pai && (!out.ui || o.headless)) {   // PAI requests are served by the editor's frame (its history and edit / play state)
            std::cerr << "--pai needs the editor: it cannot be combined with --no-ui or --headless (use --hidden for no window)\n";
            return 64;
        }
        return 0;
    }

    bool AddAssetDirectory(const std::string& directory) {
        const std::string resolved = Ogen::Assets::ResolveDirectory(directory);
        if (resolved.empty()) return false;
        Ogen::Assets::AddSearchPath(resolved);
        return true;
    }

    void Host::RegisterScenes(Ogen::SceneManager& scenes) {
        RegisterEmptyScene(scenes, Config().emptyScene);
        if (registerScenes) registerScenes(scenes);
    }

    void Host::OnStart(Ogen::GameContext& ctx) {
        if (onStart) onStart(ctx);
        if (quality >= 0) Ogen::Render::ApplyQualityPreset(Ogen::Render::QualityPreset(quality));
    }

    // --open: load the file into the first scene. The editor pauses on scene load (edit mode), so
    // OnUpdate may never run before the user plays: the UI pass checks too.
    void Host::OpenPending(Ogen::GameContext& ctx) {
        if (m_opened || !ctx.CurrentScene()) return;
        m_opened = true;
        if (!openOnStart.empty()) {
            OnSceneLoaded(ctx);
            std::string status;
            if (!LoadScene(ctx, ResolveScenePath(openOnStart), &status)) Ogen::Log::Error() << status;
        }
    }

    void Host::OnUpdate(Ogen::GameContext& ctx, float dt) {
        OpenPending(ctx);
        if (onUpdate) onUpdate(ctx, dt);
    }

    void Host::OnGui(Ogen::GameContext& ctx) {
        OpenPending(ctx);
        if (onGui && onGui(ctx)) return;
        Draw(ctx);
    }

    bool Host::OnQuitRequested(Ogen::GameContext& ctx) { return Editor::OnQuitRequested(ctx); }

    int Run(Launch& launch, Host& host, std::unique_ptr<Ogen::ITestHarness> harness) {
        Ogen::AppOptions& o = launch.app;
        if (o.initialScene.empty()) o.initialScene = Config().emptyScene;
        o.enableUI = launch.ui && !o.headless;
        o.recordReplay = launch.ui && !o.headless && !o.deterministic;
        o.captureCursor = false;   // editor: orbit camera and a free cursor (F4 / V switch to first person)
        o.sceneHotkeys = false;    // R / N would discard edits; the editor's Reload / scene menus ask first
        o.pauseOnSceneLoad = o.enableUI;   // edit mode: nothing is simulated until Play (headless runs simulate at once)
        host.quality = launch.quality;
        host.openOnStart = launch.open;
        if (!launch.project.empty()) {
            std::string status;
            if (!OpenProject(launch.project, &status)) { std::cerr << status << "\n"; return 64; }
        }
        Ogen::Application app;
        if (!app.Init(o, host, std::move(harness))) {
            app.Shutdown();
            return 1;
        }
        return app.Run();
    }
}
