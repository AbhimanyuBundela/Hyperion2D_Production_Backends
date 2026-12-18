#include "ProjectData.h"
#include <algorithm>
#include <cerrno>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <limits>
#include <set>
#include <stdexcept>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#endif

namespace fs = std::filesystem;

namespace h2d::editor {

static bool fail(std::string& error, const std::string& message) {
    error = message;
    return false;
}

static bool safeName(const std::string& value) {
    return !value.empty() && value.size() < 100 &&
        value.find_first_of("/\\:*?\"<>|") == std::string::npos &&
        value != "." && value != "..";
}

static bool validAssetPath(const std::string& value) {
    if (value.empty()) return false;
    const fs::path path(value);
    if (path.is_absolute() || path.has_root_name() || path.has_root_directory()) return false;
    auto part = path.begin();
    if (part == path.end() || *part != "Assets") return false;
    for (const auto& item : path) {
        if (item == ".." || item == "." || item.empty()) return false;
    }
    return path.lexically_normal() == path;
}

static bool validFlag(int value) {
    return value == 0 || value == 1;
}

static bool validEntity(const Entity& entity) {
    const int bodyType = static_cast<int>(entity.bodyType);
    return entity.id != 0 && !entity.name.empty() && entity.name.size() <= 256 &&
        std::isfinite(entity.x) && std::isfinite(entity.y) &&
        std::isfinite(entity.w) && std::isfinite(entity.h) &&
        std::isfinite(entity.angle) && std::isfinite(entity.gravityScale) &&
        std::isfinite(entity.linearDamping) && std::isfinite(entity.friction) &&
        std::isfinite(entity.restitution) && std::isfinite(entity.moveSpeed) &&
        std::isfinite(entity.jumpImpulse) && entity.w > 0.f && entity.h > 0.f &&
        entity.linearDamping >= 0.f && entity.friction >= 0.f &&
        entity.restitution >= 0.f && entity.moveSpeed >= 0.f &&
        entity.jumpImpulse >= 0.f && bodyType >= 0 && bodyType <= 2;
}

static bool validateProject(const std::string& projectName, std::uint64_t next,
                            const std::vector<Asset>& projectAssets,
                            const std::vector<Entity>& projectEntities,
                            std::string& error) {
    if (!safeName(projectName)) return fail(error, "Invalid project name");
    if (next == 0) return fail(error, "Invalid next asset/entity ID");
    if (projectAssets.size() > 100000 || projectEntities.size() > 100000)
        return fail(error, "Project contains too many records");

    std::set<std::uint64_t> ids;
    std::set<std::uint64_t> assetIds;
    std::uint64_t maximumId = 0;
    for (const auto& asset : projectAssets) {
        if (asset.id == 0 || !ids.insert(asset.id).second)
            return fail(error, "Invalid or duplicate asset ID");
        if (!validAssetPath(asset.relativePath))
            return fail(error, "Unsafe asset path");
        assetIds.insert(asset.id);
        maximumId = std::max(maximumId, asset.id);
    }

    for (const auto& entity : projectEntities) {
        if (!validEntity(entity) || !ids.insert(entity.id).second)
            return fail(error, "Invalid or duplicate entity record");
        if (entity.textureId != 0 && !assetIds.contains(entity.textureId))
            return fail(error, "Entity references an unknown texture");
        maximumId = std::max(maximumId, entity.id);
    }

    if (next <= maximumId) return fail(error, "Next ID must exceed every existing ID");
    return true;
}

bool Project::Create(const fs::path& folder, const std::string& projectName, std::string& error) {
    if (folder.empty() || !safeName(projectName)) return fail(error, "Invalid project path or name");
    std::error_code ec;
    const fs::path projectPath = fs::absolute(folder, ec);
    if (ec) return fail(error, ec.message());
    const bool folderExisted = fs::exists(projectPath, ec);
    if (ec) return fail(error, ec.message());
    if (folderExisted && !fs::is_directory(projectPath, ec))
        return fail(error, "Project path is not a directory");
    if (ec) return fail(error, ec.message());
    if (fs::exists(projectPath / "Project.h2d", ec))
        return fail(error, "Project already exists in this directory");
    if (ec) return fail(error, ec.message());
    const bool assetsExisted = fs::exists(projectPath / "Assets", ec);
    if (ec) return fail(error, ec.message());
    fs::create_directories(projectPath / "Assets", ec);
    if (ec) return fail(error, ec.message());

    root = projectPath;
    name = projectName;
    assets.clear();
    entities.clear();
    nextId = 1;
    if (Save(error)) return true;

    root.clear();
    name.clear();
    assets.clear();
    entities.clear();
    nextId = 1;
    std::error_code cleanupError;
    if (!assetsExisted) fs::remove(projectPath / "Assets", cleanupError);
    if (!folderExisted) fs::remove(projectPath, cleanupError);
    return false;
}

bool Project::Open(const fs::path& folder, std::string& error) {
    std::error_code ec;
    const fs::path projectPath = fs::absolute(folder, ec);
    if (ec) return fail(error, ec.message());
    std::ifstream file(projectPath / "Project.h2d");
    if (!file) return fail(error, "Project.h2d not found");

    std::string magic;
    std::string projectName;
    std::uint64_t next = 1;
    std::size_t assetCount = 0;
    std::size_t entityCount = 0;
    if (!(file >> magic) || (magic != "H2D_PROJECT_1" && magic != "H2D_PROJECT_2") ||
        !(file >> std::quoted(projectName) >> next >> assetCount) || assetCount > 100000)
        return fail(error, "Invalid project file");

    std::vector<Asset> loadedAssets;
    loadedAssets.reserve(assetCount);
    for (std::size_t i = 0; i < assetCount; ++i) {
        Asset asset;
        if (!(file >> asset.id >> std::quoted(asset.relativePath)))
            return fail(error, "Invalid asset record");
        loadedAssets.push_back(std::move(asset));
    }

    if (!(file >> entityCount) || entityCount > 100000)
        return fail(error, "Invalid entity count");
    std::vector<Entity> loadedEntities;
    loadedEntities.reserve(entityCount);
    for (std::size_t i = 0; i < entityCount; ++i) {
        Entity entity;
        if (!(file >> entity.id >> std::quoted(entity.name) >> entity.textureId >>
              entity.x >> entity.y >> entity.w >> entity.h >> entity.angle))
            return fail(error, "Invalid entity record");

        if (magic == "H2D_PROJECT_2") {
            int sprite = 0;
            int camera = 0;
            int rigidbody = 0;
            int collider = 0;
            int player = 0;
            int bodyType = 0;
            int sensor = 0;
            if (!(file >> sprite >> camera >> rigidbody >> collider >> player >> bodyType >>
                  entity.gravityScale >> entity.linearDamping >> entity.friction >>
                  entity.restitution >> sensor >> entity.moveSpeed >> entity.jumpImpulse))
                return fail(error, "Invalid v2 component record");
            if (!validFlag(sprite) || !validFlag(camera) || !validFlag(rigidbody) ||
                !validFlag(collider) || !validFlag(player) || !validFlag(sensor))
                return fail(error, "Invalid component flag");
            if (bodyType < 0 || bodyType > 2)
                return fail(error, "Invalid physics body type");
            entity.sprite = sprite != 0;
            entity.camera = camera != 0;
            entity.rigidbody = rigidbody != 0;
            entity.collider = collider != 0;
            entity.player = player != 0;
            entity.bodyType = static_cast<BodyType>(bodyType);
            entity.sensor = sensor != 0;
        }
        loadedEntities.push_back(std::move(entity));
    }

    file >> std::ws;
    if (!file.eof()) return fail(error, "Unexpected data after project records");
    if (!validateProject(projectName, next, loadedAssets, loadedEntities, error)) return false;

    root = projectPath;
    name = std::move(projectName);
    nextId = next;
    assets = std::move(loadedAssets);
    entities = std::move(loadedEntities);
    return true;
}

bool Project::Save(std::string& error) const {
    if (!Ready()) return fail(error, "No project open");
    if (!validateProject(name, nextId, assets, entities, error)) return false;

    const fs::path target = root / "Project.h2d";
    const fs::path temporary = root / "Project.h2d.tmp";
    std::ofstream file(temporary, std::ios::trunc);
    if (!file) return fail(error, "Cannot write project file");

    file << std::setprecision(std::numeric_limits<float>::max_digits10);
    file << "H2D_PROJECT_2\n" << std::quoted(name) << ' ' << nextId << '\n';
    file << assets.size() << '\n';
    for (const auto& asset : assets)
        file << asset.id << ' ' << std::quoted(asset.relativePath) << '\n';
    file << entities.size() << '\n';
    for (const auto& entity : entities) {
        file << entity.id << ' ' << std::quoted(entity.name) << ' ' << entity.textureId << ' '
             << entity.x << ' ' << entity.y << ' ' << entity.w << ' ' << entity.h << ' '
             << entity.angle << ' ' << int(entity.sprite) << ' ' << int(entity.camera) << ' '
             << int(entity.rigidbody) << ' ' << int(entity.collider) << ' ' << int(entity.player) << ' '
             << int(entity.bodyType) << ' ' << entity.gravityScale << ' ' << entity.linearDamping << ' '
             << entity.friction << ' ' << entity.restitution << ' ' << int(entity.sensor) << ' '
             << entity.moveSpeed << ' ' << entity.jumpImpulse << '\n';
    }
    file.flush();
    if (!file) {
        file.close();
        std::error_code cleanupError;
        fs::remove(temporary, cleanupError);
        return fail(error, "Write failed");
    }
    file.close();
    if (file.fail()) {
        std::error_code cleanupError;
        fs::remove(temporary, cleanupError);
        return fail(error, "Failed to close project file");
    }

#ifdef _WIN32
    if (!MoveFileExW(temporary.c_str(), target.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        const auto code = GetLastError();
        std::error_code cleanupError;
        fs::remove(temporary, cleanupError);
        return fail(error, "Could not replace project file (Windows error " + std::to_string(code) + ")");
    }
#else
    if (std::rename(temporary.c_str(), target.c_str()) != 0) {
        const std::error_code renameError(errno, std::generic_category());
        std::error_code cleanupError;
        fs::remove(temporary, cleanupError);
        return fail(error, renameError.message());
    }
#endif
    return true;
}

bool Project::Import(const fs::path& source, std::string& error) {
    if (!Ready()) return fail(error, "Create or open a project first");
    if (nextId == 0 || nextId == std::numeric_limits<std::uint64_t>::max())
        return fail(error, "Project ID space exhausted");
    std::error_code ec;
    if (!fs::is_regular_file(source, ec) || ec)
        return fail(error, "Source file does not exist");

    std::string extension = source.extension().string();
    std::transform(extension.begin(), extension.end(), extension.begin(),
                   [](unsigned char value) { return static_cast<char>(std::tolower(value)); });
    if (extension != ".bmp" && extension != ".png" &&
        extension != ".jpg" && extension != ".jpeg")
        return fail(error, "Supported textures: BMP, PNG, JPG");

    const fs::path destination = root / "Assets" / source.filename();
    if (fs::exists(destination, ec)) {
        if (ec) return fail(error, ec.message());
        return fail(error, "Filename already exists in Assets");
    }
    if (ec) return fail(error, ec.message());
    fs::copy_file(source, destination, fs::copy_options::none, ec);
    if (ec) return fail(error, ec.message());

    const std::uint64_t importedId = nextId;
    assets.push_back({importedId, (fs::path("Assets") / source.filename()).generic_string()});
    ++nextId;
    if (Save(error)) return true;

    assets.pop_back();
    nextId = importedId;
    std::error_code cleanupError;
    fs::remove(destination, cleanupError);
    return false;
}

Entity& Project::AddEntity() {
    if (nextId == 0 || nextId == std::numeric_limits<std::uint64_t>::max())
        throw std::overflow_error("Project ID space exhausted");
    Entity entity;
    entity.id = nextId++;
    entity.name = "Entity " + std::to_string(entity.id);
    entities.push_back(std::move(entity));
    return entities.back();
}

const Asset* Project::FindAsset(std::uint64_t id) const {
    for (const auto& asset : assets)
        if (asset.id == id) return &asset;
    return nullptr;
}

}
