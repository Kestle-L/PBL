#pragma once

#include <cmath>

/**
 * @file math3d.h
 * @brief MiniGallery 的基础三维数学：向量、列主序矩阵、变换、观察与投影。
 * - 矩阵按列主序存储，m[col * 4 + row] 对应第 col 列、第 row 行；
 * - 坐标使用右手系，相机沿 -Z 方向观察；
 * - 投影后的 NDC 深度范围是 [-1, 1]；
 * - 旋转函数的参数单位是弧度。
 */

namespace gallery
{
    struct Vec2
    {
        float x = 0.0f;
        float y = 0.0f;
    };

    /// 二维向量的逐分量加法。
    inline Vec2 operator+(const Vec2& a, const Vec2& b) { return Vec2{ a.x + b.x, a.y + b.y }; }

    /// 二维向量的逐分量减法。
    inline Vec2 operator-(const Vec2& a, const Vec2& b) { return Vec2{ a.x - b.x, a.y - b.y }; }

    /// 二维向量与标量相乘。
    inline Vec2 operator*(const Vec2& a, float s) { return Vec2{ a.x * s, a.y * s }; }

    /// 标量与二维向量相乘（交换律写法）。
    inline Vec2 operator*(float s, const Vec2& a) { return a * s; }

    struct Vec3
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
    };

    /// 三维向量的逐分量加法。
    inline Vec3 operator+(const Vec3& a, const Vec3& b) { return Vec3{ a.x + b.x, a.y + b.y, a.z + b.z }; }

    /// 三维向量的逐分量减法。
    inline Vec3 operator-(const Vec3& a, const Vec3& b) { return Vec3{ a.x - b.x, a.y - b.y, a.z - b.z }; }

    /// 三维向量取反。
    inline Vec3 operator-(const Vec3& a) { return Vec3{ -a.x, -a.y, -a.z }; }

    /// 三维向量与标量相乘、相除。
    inline Vec3 operator*(const Vec3& a, float s) { return Vec3{ a.x * s, a.y * s, a.z * s }; }
    inline Vec3 operator*(float s, const Vec3& a) { return a * s; }
    inline Vec3 operator/(const Vec3& a, float s) { return Vec3{ a.x / s, a.y / s, a.z / s }; }

    /// 两个三维向量的逐分量乘法（不是点积）。
    inline Vec3 operator*(const Vec3& a, const Vec3& b) { return Vec3{ a.x * b.x, a.y * b.y, a.z * b.z }; }

    /**
     * @brief 三维向量点积。
     * @return a.x*b.x + a.y*b.y + a.z*b.z。
     */
    inline float dot(const Vec3& a, const Vec3& b)
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    /**
     * @brief 三维向量叉积。
     * @return 右手系下的 a × b；长度等于两向量张成的平行四边形面积。
     */
    inline Vec3 cross(const Vec3& a, const Vec3& b)
    {
        return Vec3{
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        };
    }

    /// 三维向量长度
    inline float length(const Vec3& v)
    {
        return std::sqrt(dot(v, v));
    }

    /// 单位化三维向量；长度接近 0 时返回零向量，避免除零
    inline Vec3 normalize(const Vec3& v)
    {
        const float len = length(v);
        return (len > 1e-8f) ? v / len : Vec3{ 0.0f, 0.0f, 0.0f };
    }

    struct Vec4
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float w = 0.0f;
    };

    /// 四维齐次向量的基础算术运算
    inline Vec4 operator+(const Vec4& a, const Vec4& b) { return Vec4{ a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }; }
    inline Vec4 operator-(const Vec4& a, const Vec4& b) { return Vec4{ a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }; }
    inline Vec4 operator*(const Vec4& a, float s) { return Vec4{ a.x * s, a.y * s, a.z * s, a.w * s }; }
    inline Vec4 operator*(float s, const Vec4& a) { return a * s; }

    /**
     * @brief 4×4 矩阵，列主序存储
     * 默认构造为全零矩阵；需要单位矩阵时显式调用 identity()
     * m[col * 4 + row] 位于第 col 列、第 row 行
     */
    struct Mat4
    {
        float m[16];

        Mat4()
        {
            for (float& value : m)
                value = 0.0f;
        }

        /// 返回 4×4 单位矩阵。
        static Mat4 identity()
        {
            Mat4 result;
            result.m[0] = 1.0f;
            result.m[5] = 1.0f;
            result.m[10] = 1.0f;
            result.m[15] = 1.0f;
            return result;
        }
    };

    /**
     * @brief 列主序矩阵乘法。
     * @return 先作用 b，再作用 a 的复合矩阵 a × b。
     */
    inline Mat4 multiply(const Mat4& a, const Mat4& b)
    {
        Mat4 result;
        for (int col = 0; col < 4; ++col)
        {
            for (int row = 0; row < 4; ++row)
            {
                float sum = 0.0f;
                for (int k = 0; k < 4; ++k)
                    sum += a.m[k * 4 + row] * b.m[col * 4 + k];
                result.m[col * 4 + row] = sum;
            }
        }
        return result;
    }

    /// 矩阵乘法的运算符写法。
    inline Mat4 operator*(const Mat4& a, const Mat4& b) { return multiply(a, b); }

    /// 4×4 矩阵左乘齐次列向量。
    inline Vec4 operator*(const Mat4& mat, const Vec4& v)
    {
        return Vec4{
            mat.m[0] * v.x + mat.m[4] * v.y + mat.m[8] * v.z + mat.m[12] * v.w,
            mat.m[1] * v.x + mat.m[5] * v.y + mat.m[9] * v.z + mat.m[13] * v.w,
            mat.m[2] * v.x + mat.m[6] * v.y + mat.m[10] * v.z + mat.m[14] * v.w,
            mat.m[3] * v.x + mat.m[7] * v.y + mat.m[11] * v.z + mat.m[15] * v.w
        };
    }

    /// 构造平移矩阵：点 v 变为 v + t（w=1 时）。
    inline Mat4 translate(const Vec3& t)
    {
        Mat4 result = Mat4::identity();
        result.m[12] = t.x;
        result.m[13] = t.y;
        result.m[14] = t.z;
        return result;
    }

    /// 构造缩放矩阵：三个轴分别乘以 s.x、s.y、s.z。
    inline Mat4 scale(const Vec3& s)
    {
        Mat4 result = Mat4::identity();
        result.m[0] = s.x;
        result.m[5] = s.y;
        result.m[10] = s.z;
        return result;
    }

    /**
     * @brief 绕 X 轴旋转的齐次矩阵。
     * @param radians 旋转角，单位弧度；右手定则下 y 转向 z。
     */
    inline Mat4 rotateX(float radians)
    {
        const float c = std::cos(radians);
        const float s = std::sin(radians);
        Mat4 result = Mat4::identity();
        result.m[5] = c;
        result.m[6] = s;
        result.m[9] = -s;
        result.m[10] = c;
        return result;
    }

    /**
     * @brief 绕 Y 轴旋转的齐次矩阵。
     * @param radians 旋转角，单位弧度；右手定则下 z 转向 x。
     */
    inline Mat4 rotateY(float radians)
    {
        const float c = std::cos(radians);
        const float s = std::sin(radians);
        Mat4 result = Mat4::identity();
        result.m[0] = c;
        result.m[2] = -s;
        result.m[8] = s;
        result.m[10] = c;
        return result;
    }

    /**
     * @brief 绕 Z 轴旋转的齐次矩阵。
     * @param radians 旋转角，单位弧度；右手定则下 x 转向 y。
     */
    inline Mat4 rotateZ(float radians)
    {
        const float c = std::cos(radians);
        const float s = std::sin(radians);
        Mat4 result = Mat4::identity();
        result.m[0] = c;
        result.m[1] = s;
        result.m[4] = -s;
        result.m[5] = c;
        return result;
    }

    /**
     * @brief 构造世界坐标到相机坐标的观察矩阵。
     * @param eye    相机位置（世界坐标）。
     * @param center 注视点（世界坐标）。
     * @param up     相机上方向参考。
     * @return 相机朝 -Z 的右手系观察矩阵；eye 被映射到相机空间原点。
     */
    inline Mat4 lookAt(const Vec3& eye, const Vec3& center, const Vec3& up)
    {
        const Vec3 f = normalize(center - eye);
        const Vec3 right = normalize(cross(f, up));
        const Vec3 cameraUp = cross(right, f);

        Mat4 result = Mat4::identity();
        result.m[0] = right.x;
        result.m[4] = right.y;
        result.m[8] = right.z;
        result.m[12] = -dot(right, eye);

        result.m[1] = cameraUp.x;
        result.m[5] = cameraUp.y;
        result.m[9] = cameraUp.z;
        result.m[13] = -dot(cameraUp, eye);

        result.m[2] = -f.x;
        result.m[6] = -f.y;
        result.m[10] = -f.z;
        result.m[14] = dot(f, eye);

        result.m[3] = 0.0f;
        result.m[7] = 0.0f;
        result.m[11] = 0.0f;
        result.m[15] = 1.0f;
        return result;
    }

    /**
     * @brief 构造透视投影矩阵。
     * @param fovYRadians 垂直视角，单位弧度。
     * @param aspect      宽高比 width / height。
     * @param nearPlane   近平面距离，必须为正。
     * @param farPlane    远平面距离，必须大于 nearPlane。
     * @return 裁剪空间 z 范围 [-w, w]、NDC z 范围 [-1, 1] 的投影矩阵。
     */
    inline Mat4 perspective(float fovYRadians, float aspect, float nearPlane, float farPlane)
    {
        const float t = 1.0f / std::tan(fovYRadians * 0.5f);
        Mat4 result;
        result.m[0] = t / aspect;
        result.m[5] = t;
        result.m[10] = (farPlane + nearPlane) / (nearPlane - farPlane);
        result.m[11] = -1.0f;
        result.m[14] = (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);
        return result;
    }
}
