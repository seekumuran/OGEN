// An OGEN application built against the installed SDK (find_package(OGEN), Ogen::Editor).
//
//   sdk_consumer --headless      deterministic simulation without a window: a ball dropped onto a
//                                floor, a scene file round trip, an asset database; prints the
//                                results and exits 0 when every check holds (used by ctest).
//   sdk_consumer                 the same scene in the OGEN editor (window, UI).
#include "EditorApp.h"                       // OgenEditor (include/OgenEditor)

#include "Ogen/Assets/AssetDatabase.h"
#include "Ogen/Cad/Document.h"            // OgenCad (shared library)
#include "Ogen/Framework/GameContext.h"
#include "Ogen/Framework/SceneManager.h"
#include "Ogen/Runtime/Application.h"
#include "Ogen/Runtime/Game.h"
#include "Ogen/Scene/Scene.h"
#include "Ogen/Scene/SceneSerializer.h"
#include "Ogen/Version.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <memory>
#include <string>

namespace {
    class DropScene : public Ogen::Scene {
    public:
        DropScene() : Scene("Drop") {}
        void OnEnter(Ogen::GameContext&) override {
            Ogen::Entity floor = CreateEntity("Floor");
            floor.Get<Ogen::Transform>().position = { 0.0f, -0.5f, 0.0f };
            floor.Get<Ogen::Transform>().scale = { 10.0f, 1.0f, 10.0f };
            floor.Add<Ogen::MeshRenderer>(Ogen::MeshRenderer{ "Cube", "" });
            floor.Add<Ogen::Collider>().shape.halfExtents = glm::vec3(0.5f);
            Ogen::Entity ball = CreateEntity("Ball");
            ball.Get<Ogen::Transform>().position = { 0.0f, 5.0f, 0.0f };
            ball.Add<Ogen::MeshRenderer>(Ogen::MeshRenderer{ "Sphere", "" });
            Ogen::Collider c;
            c.shape.shape = Ogen::Physics::ShapeType::Sphere;
            c.shape.radius = 0.5f;
            ball.Add<Ogen::Collider>(c);
            ball.Add<Ogen::Rigidbody>().mass = 2.0f;
            Ogen::Entity sun = CreateEntity("Sun");
            sun.Add<Ogen::Light>().type = Ogen::LightType::Directional;
        }
    };

    // Headless: the game observes the scene at shutdown.
    class HeadlessGame : public Ogen::IGame {
    public:
        float ballHeight = -1.0f;
        bool roundTrip = false;
        size_t entities = 0;
        void RegisterScenes(Ogen::SceneManager& scenes) override { scenes.Register("Drop", [] { return std::make_unique<DropScene>(); }); }
        void OnUpdate(Ogen::GameContext& ctx, float) override {
            Ogen::Scene* scene = ctx.CurrentScene();
            if (!scene) return;
            if (Ogen::Entity ball = scene->FindByName("Ball")) ballHeight = ball.WorldPosition().y;
            entities = scene->EntityCount();
            const std::string json = Ogen::SceneSerializer::ToJson(*scene);
            Ogen::Scene copy(scene->Name());   // same name: the JSON must match exactly
            roundTrip = Ogen::SceneSerializer::FromJson(copy, json) && copy.EntityCount() == scene->EntityCount() && Ogen::SceneSerializer::ToJson(copy) == json;
        }
    };

    int Headless() {
        std::printf("OGEN SDK consumer: OGEN %s (version macro %d)\n", OGEN_VERSION_STRING, OGEN_VERSION);
        HeadlessGame game;
        Ogen::AppOptions options;
        options.headless = true;
        options.deterministic = true;
        options.maxFrames = 180;      // 3 s at 60 Hz
        options.initialScene = "Drop";
        options.runDirectory = (std::filesystem::temp_directory_path() / "ogen_sdk_consumer").string();
        Ogen::Application app;
        if (!app.Init(options, game)) { std::printf("OGEN SDK consumer: FAILED (Application::Init)\n"); return 1; }
        app.Run();
        // asset database: a project folder with one generated mesh
        const std::filesystem::path project = std::filesystem::temp_directory_path() / "ogen_sdk_consumer_assets";
        std::error_code ec;
        std::filesystem::remove_all(project, ec);
        std::filesystem::create_directories(project / "meshes", ec);
        { std::FILE* f = std::fopen((project / "meshes" / "tri.obj").string().c_str(), "wb"); if (f) { std::fputs("v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 2 3\n", f); std::fclose(f); } }
        Ogen::AssetDatabase db;
        const bool dbOk = db.Open(project.string(), nullptr, false) && db.List().size() == 1 && db.List()[0].type == Ogen::AssetType::Mesh;
        // CAD: a parametric plate with a hole, rebuilt after a parameter change
        Ogen::Cad::Document part;
        part.SetParameter("w", "30");
        Ogen::Cad::Feature plate;
        plate.type = Ogen::Cad::FeatureType::Box;
        plate.values = { { "x", "w" }, { "y", "20" }, { "z", "5" } };
        part.AddFeature(plate);
        Ogen::Cad::Sketch hole;
        hole.AddCircleAt(10, 10, 3);
        Ogen::Cad::Feature holeSketch;
        holeSketch.type = Ogen::Cad::FeatureType::Sketch;
        holeSketch.sketch = hole;
        const Ogen::Cad::Id hs = part.AddFeature(holeSketch);
        Ogen::Cad::Feature cut;
        cut.type = Ogen::Cad::FeatureType::Extrude;
        cut.profileSketch = hs;
        cut.op = Ogen::Cad::FeatureOp::Cut;
        cut.values["distance"] = "5";
        part.AddFeature(cut);
        part.SetParameter("w", "40");
        const Ogen::Cad::RegenerateResult regen = part.Regenerate();
        const double volume = Ogen::Cad::Kernel::Measure(part.Result()).volume;
        const bool kernel = Ogen::Cad::Kernel::Available();
        const bool cadOk = kernel ? regen.ok && std::fabs(volume - (40.0 * 20.0 * 5.0 - 3.14159265358979 * 9.0 * 5.0)) < 0.01 : !regen.ok;
        std::printf("OGEN SDK consumer: CAD kernel %s, plate volume %.3f mm^3 (%s)\n", Ogen::Cad::Kernel::Name().c_str(), volume, cadOk ? "ok" : "FAILED");
        const bool fell = game.ballHeight > 0.3f && game.ballHeight < 0.7f;   // resting on the floor (radius 0.5)
        std::printf("OGEN SDK consumer: ball at %.3f m after 3 s (%s), %zu entities, scene JSON round trip %s, asset database %s\n",
                    double(game.ballHeight), fell ? "resting on the floor" : "NOT on the floor", game.entities, game.roundTrip ? "ok" : "FAILED", dbOk ? "ok" : "FAILED");
        const bool ok = fell && game.roundTrip && dbOk && cadOk && game.entities >= 3;   // floor, ball, sun (+ the engine's camera)
        std::printf("OGEN SDK consumer: %s\n", ok ? "OK" : "FAILED");
        return ok ? 0 : 1;
    }
}

int main(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) if (std::strcmp(argv[i], "--headless") == 0) return Headless();
    Editor::Launch launch;
    launch.app.windowTitle = "SDK consumer - OGEN";
    launch.app.initialScene = "Drop";
    if (const int code = Editor::ParseCommandLine(argc, argv, "sdk_consumer", launch)) return code == -1 ? 0 : code;
    Editor::AppConfig config;
    config.title = "SDK CONSUMER";
    Editor::Configure(config);
    Editor::Host host;
    host.registerScenes = [](Ogen::SceneManager& scenes) {
        Editor::RegisterEmptyScene(scenes);
        scenes.Register("Drop", [] { return std::make_unique<DropScene>(); });
    };
    return Editor::Run(launch, host);
}
