#pragma once

#include "config.h"
#include "math3d.h"
#include "scene.h"

namespace gallery
{
    // 平面 / Gouraud / Phong 模式由 Renderer 控制调用位置；
    // 该函数只负责一个表面采样点的局部直接光照与贴图合成。
    Vec3 evaluateDirectLight(
        const Scene& scene,
        const SceneObject& object,
        const Vec3& worldPosition,
        const Vec3& normal,
        const Vec3& viewDirection);
}
