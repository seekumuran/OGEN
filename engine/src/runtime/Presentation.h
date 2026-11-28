#pragma once
// Installs the scene presentation backends: Ogen::Render for meshes/lights/cameras (omitted in
// headless runs) and Ogen::Audio for AudioSource playback.
namespace Ogen::Presentation {
    void Install(bool withRenderer);
    void Uninstall();
}
