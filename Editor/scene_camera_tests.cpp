#include "SceneCamera.h"
#include <cmath>
#include <stdexcept>
#include <string>

static void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

int main() {
    using namespace h2d::editor;

    SceneCamera2D camera;
    std::vector<Entity> entities(2);
    entities[0].x = -640.f;
    entities[0].y = -360.f;
    entities[0].w = 2560.f;
    entities[0].h = 1440.f;
    entities[1].x = 300.f;
    entities[1].y = 200.f;
    entities[1].w = 40.f;
    entities[1].h = 60.f;
    entities[1].player = true;

    camera.Update(entities, 1.f / 60.f, 1280.f, 720.f);
    const ViewportRect viewport = camera.FitViewport(100.f, 50.f, 1000.f, 700.f);
    require(std::abs(viewport.width / viewport.height - 16.f / 9.f) < 0.001f,
            "Viewport aspect ratio was not preserved");
    require(std::abs(camera.ScreenToWorldX(camera.WorldToScreenX(320.f, viewport), viewport) - 320.f) < 0.001f,
            "Horizontal camera conversion was not reversible");
    require(std::abs(camera.ScreenToWorldY(camera.WorldToScreenY(230.f, viewport), viewport) - 230.f) < 0.001f,
            "Vertical camera conversion was not reversible");

    camera.SetZoom(2.f);
    require(camera.Zoom() == 2.f, "Camera zoom did not update");
    camera.SetZoom(100.f);
    require(camera.Zoom() == 4.f, "Camera zoom upper bound was not enforced");
    camera.SetZoom(0.f);
    require(camera.Zoom() == 0.25f, "Camera zoom lower bound was not enforced");

    entities[0].camera = true;
    entities[0].x = 1000.f;
    entities[0].y = 400.f;
    camera.Reset();
    camera.Update(entities, 1.f / 60.f, 800.f, 450.f);
    const ViewportRect zoomedViewport = camera.FitViewport(0.f, 0.f, 1280.f, 720.f);
    require(std::abs(camera.ScreenToWorldX(zoomedViewport.x + zoomedViewport.width * 0.5f, zoomedViewport) - 2280.f) < 0.001f,
            "Camera component was not selected as the target");

    camera.Reset();
    camera.Update({}, 1.f / 60.f, 1280.f, 720.f);
    return 0;
}
