#include "ProjectData.h"
#include "SceneRuntime.h"
#include <filesystem>
#include <stdexcept>
#include <string>

static void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

int main() {
    namespace fs = std::filesystem;
    using namespace h2d::editor;

    const fs::path folder = fs::temp_directory_path() / "hyperion2d_scene_runtime_test";
    fs::remove_all(folder);

    Project project;
    std::string error;
    require(project.Create(folder, "RuntimeTest", error), error);

    Entity& floor = project.AddEntity();
    floor.name = "Floor";
    floor.x = -500.f;
    floor.y = 200.f;
    floor.w = 1000.f;
    floor.h = 40.f;
    floor.rigidbody = true;
    floor.collider = true;
    floor.bodyType = BodyType::Static;

    Entity& player = project.AddEntity();
    player.name = "Player";
    player.x = 0.f;
    player.y = 80.f;
    player.w = 40.f;
    player.h = 60.f;
    player.rigidbody = true;
    player.collider = true;
    player.player = true;
    player.bodyType = BodyType::Dynamic;
    player.moveSpeed = 300.f;
    player.jumpImpulse = 7.f;

    require(project.Save(error), error);

    SceneRuntime runtime;
    require(!runtime.Start(Project{}, error), "Runtime started without an open project");
    require(runtime.State() == RuntimeState::Stopped, "Failed start changed runtime state");

    require(runtime.Start(project, error), error);
    require(runtime.State() == RuntimeState::Playing, "Runtime did not enter playing state");
    require(runtime.Entities().size() == 2, "Runtime did not copy scene entities");

    const float originalProjectX = project.entities[1].x;
    const float originalProjectY = project.entities[1].y;
    runtime.Update(1.f / 30.f, 1.f, false);
    require(runtime.Entities()[1].x > originalProjectX, "Player horizontal movement did not update");
    require(runtime.Entities()[1].y > player.y, "Physics did not advance the player");
    require(project.entities[1].y == originalProjectY, "Runtime modified editor project data");

    runtime.Pause();
    require(runtime.State() == RuntimeState::Paused, "Runtime did not pause");
    const float pausedX = runtime.Entities()[1].x;
    const float pausedY = runtime.Entities()[1].y;
    runtime.Update(0.1f, -1.f, false);
    require(runtime.Entities()[1].x == pausedX && runtime.Entities()[1].y == pausedY,
            "Paused runtime continued simulating");
    require(runtime.StepFrame(0.f, false), "Paused runtime rejected a single frame");
    require(runtime.Entities()[1].y > pausedY, "Single frame did not advance physics");

    const float steppedY = runtime.Entities()[1].y;
    require(runtime.StepFrame(0.f, false), "Second paused step failed");
    require(runtime.Entities()[1].y > steppedY, "Second single frame did not advance physics");

    runtime.Resume();
    require(runtime.State() == RuntimeState::Playing, "Runtime did not resume");
    runtime.Stop();
    require(runtime.State() == RuntimeState::Stopped, "Runtime did not stop");
    require(runtime.Entities().empty(), "Stop did not clear runtime entities");
    require(project.entities[1].y == originalProjectY, "Stopping runtime modified editor project data");

    fs::remove_all(folder);
    return 0;
}
