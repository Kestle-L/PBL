#pragma once

#include <string>
#include <vector>

#include "config.h"
#include "math3d.h"
#include "mesh.h"

namespace gallery
{
    struct Material
    {
        Vec3 baseColor{ 0.8f, 0.8f, 0.8f };
        Vec3 emissive{ 0.0f, 0.0f, 0.0f };
        float diffuse = 0.8f;
        float specular = 0.2f;
        float shininess = 32.0f;
        float reflectivity = 0.0f;
        TextureId textureId = TextureId::None;
    };

    struct Light
    {
        Vec3 position{ 0.65f, 2.10f, 0.40f };
        Vec3 target{ 0.40f, 1.00f, -1.25f };
        float halfAngleDeg = kLightHalfAngleDeg;
        Vec3 color{ 1.0f, 0.95f, 0.85f };
        float intensity = 1.0f;
    };

    struct SceneObject
    {
        int id = 0;
        std::string name;
        Mesh mesh;
        Mat4 model = Mat4::identity();
        Material material;
        bool castsShadow = true;
        bool isMirror = false;
    };

    struct Scene
    {
        std::vector<SceneObject> objects;
        Light light;
        ObjectId focusPoint = ObjectId::ReceiverWall;
    };

    // 建立默认基线；按实验编号恢复到计划书定义的改前状态。
    Scene createBaselineScene();
    void resetSceneForExperiment(Scene& scene, ExperimentId experiment);
}
