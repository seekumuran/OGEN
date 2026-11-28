// Compatibility with the pre-1.1 product name (PHISIKS, renamed OGEN in 1.1.0): the deprecated
// forwarding headers and namespace alias, and files written by PHISIKS (scene, CAD document).
#include "TestFramework.h"

#include "Phisiks/Cad/Document.h"            // deprecated forwarding headers
#include "Phisiks/Scene/Scene.h"
#include "Phisiks/Scene/SceneSerializer.h"
#include "Phisiks/Version.h"
#include "Ogen/Assets/AssetDatabase.h"

#include <type_traits>

TEST_CASE("Rename compatibility: Phisiks:: names and headers are the OGEN ones") {
    static_assert(std::is_same_v<Phisiks::Scene, Ogen::Scene>);
    static_assert(std::is_same_v<Phisiks::Cad::Document, Ogen::Cad::Document>);
    CHECK(PHISIKS_VERSION == OGEN_VERSION);
    CHECK(std::string(PHISIKS_VERSION_STRING) == OGEN_VERSION_STRING);
}

TEST_CASE("Rename compatibility: files written by PHISIKS load; new files use the OGEN ids") {
    Ogen::Scene scene("old");
    std::string error;
    CHECK(Ogen::SceneSerializer::FromJson(scene, R"({"format":"phisiks-scene","version":2,"entities":[{"id":"00000000000000aa","name":"Old part"}]})", &error));
    CHECK(scene.FindByName("Old part"));
    CHECK(Ogen::SceneSerializer::ToJson(scene).find("\"ogen-scene\"") != std::string::npos);
    Ogen::Cad::Document doc;
    CHECK(Ogen::Cad::Document::FromJson(R"({"format":"phisiks-cad","version":1,"unit":"mm","parameters":[{"name":"w","expression":"4"}],"features":[]})", doc, &error));
    double w = 0;
    CHECK(doc.ParameterValue("w", w) && w == 4.0);
    CHECK(doc.ToJson().find("\"ogen-cad\"") != std::string::npos);
    CHECK(Ogen::AssetTypeOf("part.phcad") == Ogen::AssetType::CadDocument);
    CHECK(Ogen::AssetTypeOf("part.ogcad") == Ogen::AssetType::CadDocument);
    CHECK(!Ogen::Cad::Document::FromJson(R"({"format":"something-else","version":1})", doc, &error));
}
