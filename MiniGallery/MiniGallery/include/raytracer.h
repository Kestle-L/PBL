#pragma once

#include "camera.h"
#include "config.h"
#include "framebuffer.h"
#include "scene.h"

namespace gallery
{
    struct Ray
    {
        Vec3 origin{};
        Vec3 direction{ 0.0f, 0.0f, -1.0f };
    };

    struct RayHit
    {
        bool hit = false;
        int objectId = 0;
        float t = 0.0f;
        Vec3 position{};
        Vec3 normal{};
        Material material;
    };

    // 从停留点 S 的同一帧快照出发；E3 比较一次镜面弹射的开/关。
    class RayTracer
    {
    public:
        Framebuffer render(const Scene& scene, const Camera& camera, bool indirectEnabled) const;
        RayHit intersectScene(const Scene& scene, const Ray& ray) const;
    };
}
