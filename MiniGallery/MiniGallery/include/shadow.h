#pragma once

#include <vector>

#include "config.h"
#include "math3d.h"
#include "scene.h"

namespace gallery
{
    // 灯视图深度图；深度比较使用可调的 bias，后续补全构建与查询。
    class ShadowMap
    {
    public:
        int size = kShadowMapSize;
        std::vector<float> depth;
        Mat4 lightView = Mat4::identity();
        Mat4 lightProjection = Mat4::identity();
        float bias = kShadowBias;

        void build(const Scene& scene, const Light& light);
        float sampleDepth(const Vec3& worldPosition, const Light& light) const;
    };
}
