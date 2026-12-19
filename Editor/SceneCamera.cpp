#include "SceneCamera.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace h2d::editor {

void SceneCamera2D::Reset() {
    x_ = 0.f;
    y_ = 0.f;
    zoom_ = 1.f;
    initialized_ = false;
}

void SceneCamera2D::SetZoom(float value) {
    if (std::isfinite(value)) zoom_ = std::clamp(value, 0.25f, 4.f);
}

void SceneCamera2D::Update(const std::vector<Entity>& entities, float deltaTime, float viewWidth, float viewHeight) {
    if (entities.empty() || !std::isfinite(viewWidth) || !std::isfinite(viewHeight) ||
        viewWidth <= 0.f || viewHeight <= 0.f) {
        x_ = 640.f;
        y_ = 360.f;
        initialized_ = true;
        return;
    }

    float minX = std::numeric_limits<float>::max();
    float minY = std::numeric_limits<float>::max();
    float maxX = std::numeric_limits<float>::lowest();
    float maxY = std::numeric_limits<float>::lowest();
    const Entity* target = nullptr;

    for (const Entity& entity : entities) {
        minX = std::min(minX, entity.x);
        minY = std::min(minY, entity.y);
        maxX = std::max(maxX, entity.x + entity.w);
        maxY = std::max(maxY, entity.y + entity.h);
        if (!target && entity.camera) target = &entity;
    }

    if (!target) {
        for (const Entity& entity : entities) {
            if (entity.player) {
                target = &entity;
                break;
            }
        }
    }

    const float targetX = target ? target->x + target->w * 0.5f : (minX + maxX) * 0.5f;
    const float targetY = target ? target->y + target->h * 0.5f : (minY + maxY) * 0.5f;

    if (!initialized_) {
        x_ = targetX;
        y_ = targetY;
        initialized_ = true;
    } else if (target && std::isfinite(deltaTime) && deltaTime > 0.f) {
        const float alpha = 1.f - std::exp(-6.f * std::min(deltaTime, 0.25f));
        x_ += (targetX - x_) * alpha;
        y_ += (targetY - y_) * alpha;
    }

    const float halfWidth = viewWidth * 0.5f;
    const float halfHeight = viewHeight * 0.5f;
    x_ = maxX - minX <= viewWidth ? (minX + maxX) * 0.5f
        : std::clamp(x_, minX + halfWidth, maxX - halfWidth);
    y_ = maxY - minY <= viewHeight ? (minY + maxY) * 0.5f
        : std::clamp(y_, minY + halfHeight, maxY - halfHeight);
}

ViewportRect SceneCamera2D::FitViewport(float x, float y, float width, float height) const {
    constexpr float logicalWidth = 1280.f;
    constexpr float logicalHeight = 720.f;
    const float scale = std::max(0.0001f, std::min(width / logicalWidth, height / logicalHeight));
    const float fittedWidth = logicalWidth * scale;
    const float fittedHeight = logicalHeight * scale;
    return {x + (width - fittedWidth) * 0.5f, y + (height - fittedHeight) * 0.5f,
            fittedWidth, fittedHeight, scale * zoom_};
}

float SceneCamera2D::ScreenToWorldX(float screenX, const ViewportRect& viewport) const {
    return (screenX - viewport.x - viewport.width * 0.5f) / viewport.scale + x_;
}

float SceneCamera2D::ScreenToWorldY(float screenY, const ViewportRect& viewport) const {
    return (screenY - viewport.y - viewport.height * 0.5f) / viewport.scale + y_;
}

float SceneCamera2D::WorldToScreenX(float worldX, const ViewportRect& viewport) const {
    return viewport.x + viewport.width * 0.5f + (worldX - x_) * viewport.scale;
}

float SceneCamera2D::WorldToScreenY(float worldY, const ViewportRect& viewport) const {
    return viewport.y + viewport.height * 0.5f + (worldY - y_) * viewport.scale;
}

}
