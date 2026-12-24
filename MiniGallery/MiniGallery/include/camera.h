#pragma once

#include "config.h"
#include "math3d.h"

namespace gallery
{
    /**
     * @brief 展厅相机状态与观察/投影矩阵。
     * T = (0.15, 1.00, -0.75)，FOV 55°、宽高比 4:3、近平面 0.25。
     */
    class Camera
    {
    public:
        Vec3 position{ 0.0f, 1.35f, 1.05f }; // 相机世界坐标（停留点 S）
        Vec3 target{ 0.15f, 1.00f, -0.75f }; // 注视点 T
        Vec3 up{ 0.0f, 1.0f, 0.0f };        // 世界上方向

        float fovYDeg = kCameraFovYDeg; // 垂直视场角，单位度
        float aspect = static_cast<float>(kWindowWidth) / static_cast<float>(kWindowHeight);
        float nearPlane = kCameraNear;
        float farPlane = kCameraFar;

        /**
         * @brief 生成世界坐标到相机坐标的视图矩阵。
         * @return 由 position、target、up 决定的观察矩阵；相机沿 -Z 观察。
         */
        Mat4 viewMatrix() const;

        /**
         * @brief 生成透视投影矩阵。
         * @return fovYDeg 会换算为弧度，宽高比由 aspect 指定。
         */
        Mat4 projectionMatrix() const;
    };
}
