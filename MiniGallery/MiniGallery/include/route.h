#pragma once

#include <string>
#include <vector>

#include "framebuffer.h"
#include "math3d.h"

namespace gallery
{
    struct RouteNode
    {
        Vec3 position{};
        std::string name;
    };

    // 计划书路线：N0 → S → N2 → N3 → G；S 为停留/复位点。
    // 二维导航叠层计划用线段、圆、区域填充、二维变换与裁剪绘制。
    class CameraRoute
    {
    public:
        std::vector<RouteNode> nodes;
        float progress = 0.0f;
        bool paused = false;
        int stopNodeIndex = 1;

        Vec3 sample(float t) const;
        void draw2DOverlay(Framebuffer& target) const;
    };
}
