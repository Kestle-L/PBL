/**
 * @file camera.cpp
 * @brief 相机视图矩阵与透视投影矩阵的实现。
 */

#include "camera.h"

#include <cmath>

namespace gallery
{
    /**
     * @brief 生成世界坐标到相机坐标的视图矩阵。
     *
     * 使用位置、注视点和上方向构造右手系观察矩阵。S 点会被映射到相机
     * 空间原点，相机正前方对应相机空间 -Z。
     */
    Mat4 Camera::viewMatrix() const
    {
        return lookAt(position, target, up);
    }

    /**
     * @brief 生成透视投影矩阵。
     *
     * fovYDeg 是度，perspective() 接收弧度；nearPlane/farPlane 已由
     * Camera 的成员给出，投影后的近平面映射到 NDC z=-1，远平面映射到 +1。
     */
    Mat4 Camera::projectionMatrix() const
    {
        constexpr float kPi = 3.14159265358979323846f;
        return perspective(fovYDeg * kPi / 180.0f, aspect, nearPlane, farPlane);
    }
}
