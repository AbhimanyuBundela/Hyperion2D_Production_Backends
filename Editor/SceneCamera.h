#pragma once
#include "ProjectData.h"
#include <vector>

namespace h2d::editor {

struct ViewportRect {
    float x{};
    float y{};
    float width{};
    float height{};
    float scale{};
};

class SceneCamera2D {
public:
    void Reset();
    void SetZoom(float value);
    float Zoom() const { return zoom_; }
    void Update(const std::vector<Entity>& entities, float deltaTime, float viewWidth, float viewHeight);
    ViewportRect FitViewport(float x, float y, float width, float height) const;
    float ScreenToWorldX(float screenX, const ViewportRect& viewport) const;
    float ScreenToWorldY(float screenY, const ViewportRect& viewport) const;
    float WorldToScreenX(float worldX, const ViewportRect& viewport) const;
    float WorldToScreenY(float worldY, const ViewportRect& viewport) const;

private:
    float x_{};
    float y_{};
    float zoom_{1.f};
    bool initialized_{};
};

}
