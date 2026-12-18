#include "ProjectData.h"
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

static void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

static void writeProject(const std::filesystem::path& path, const std::string& data) {
    std::ofstream file(path / "Project.h2d", std::ios::trunc);
    file << data;
}

int main() {
    namespace fs = std::filesystem;
    using namespace h2d::editor;
    const auto dir = fs::temp_directory_path() / "hyperion2d_editor_project_test";
    const auto bmp = dir.parent_path() / "h2d_asset_test.bmp";
    fs::remove_all(dir);
    fs::remove(bmp);
    fs::create_directories(dir);
    std::string error;

    Project project;
    require(project.Create(dir, "Sample", error), error);
    Entity& entity = project.AddEntity();
    entity.name = "Hero";
    entity.x = 32.1234567f;
    entity.y = -17.7654321f;
    entity.rigidbody = true;
    entity.collider = true;
    entity.player = true;
    entity.bodyType = BodyType::Dynamic;
    entity.moveSpeed = 315.125f;
    require(project.Save(error), error);

    Project loaded;
    require(loaded.Open(dir, error), error);
    require(loaded.entities.size() == 1, "Entity count was not preserved");
    require(loaded.entities[0].name == "Hero", "Entity name was not preserved");
    require(loaded.entities[0].x == entity.x && loaded.entities[0].y == entity.y,
            "Floating-point values lost precision");
    require(loaded.entities[0].rigidbody && loaded.entities[0].collider &&
            loaded.entities[0].player && loaded.entities[0].bodyType == BodyType::Dynamic,
            "Entity components were not preserved");
    require(loaded.entities[0].moveSpeed == entity.moveSpeed, "Movement speed was not preserved");

    {
        std::ofstream file(bmp, std::ios::binary);
        file << "BMP";
    }
    require(loaded.Import(bmp, error), error);
    require(loaded.assets.size() == 1, "Asset import failed");
    require(loaded.entities[0].textureId == 0, "Unexpected texture assignment");

    Project reopened;
    require(reopened.Open(dir, error), error);
    require(reopened.assets.size() == 1, "Imported asset was not serialized");
    require(reopened.FindAsset(reopened.assets[0].id) != nullptr, "Imported asset ID lookup failed");

    const auto originalX = reopened.entities[0].x;
    reopened.entities[0].x = std::numeric_limits<float>::quiet_NaN();
    require(!reopened.Save(error), "Save accepted a non-finite entity value");
    Project afterRejectedSave;
    require(afterRejectedSave.Open(dir, error), error);
    require(afterRejectedSave.entities[0].x == originalX, "Rejected save damaged the existing project file");

    const auto tempPath = dir / "Project.h2d.tmp";
    fs::create_directory(tempPath);
    const auto failedImport = dir.parent_path() / "h2d_failed_import.png";
    {
        std::ofstream file(failedImport, std::ios::binary);
        file << "PNG";
    }
    const auto assetCountBefore = reopened.assets.size();
    const auto nextIdBefore = reopened.nextId;
    require(!reopened.Import(failedImport, error), "Import succeeded while project save was blocked");
    require(reopened.assets.size() == assetCountBefore && reopened.nextId == nextIdBefore,
            "Failed import did not roll back project metadata");
    require(!fs::exists(dir / "Assets" / failedImport.filename()),
            "Failed import left a copied asset behind");
    fs::remove_all(tempPath);

    writeProject(dir, "H2D_PROJECT_2\n\"Sample\" 3\n1\n1 \"Assets/../outside.png\"\n0\n");
    Project invalidPath;
    require(!invalidPath.Open(dir, error), "Open accepted a traversing asset path");

    writeProject(dir, "H2D_PROJECT_2\n\"Sample\" 3\n1\n1 \"Assets/one.png\"\n1\n1 \"Entity\" 0 0 0 10 10 0 1 0 0 0 0 0 1 0 0.5 0 0 260 7.5\n");
    Project duplicateIds;
    require(!duplicateIds.Open(dir, error), "Open accepted duplicate IDs");

    writeProject(dir, "H2D_PROJECT_2\n\"Sample\" 1\n0\n1\n2 \"Entity\" 0 nan 0 10 10 0 1 0 0 0 0 0 1 0 0.5 0 0 260 7.5\n");
    Project nonFinite;
    require(!nonFinite.Open(dir, error), "Open accepted a non-finite transform");

    writeProject(dir, "H2D_PROJECT_2\n\"Sample\" 1\n0\n0\nextra\n");
    Project trailingData;
    require(!trailingData.Open(dir, error), "Open accepted trailing data");

    fs::remove(bmp);
    fs::remove(failedImport);
    fs::remove_all(dir);
    std::cout << "Editor project save/open/import tests passed\n";
    return 0;
}
