/**
 * @file bezier_surface.cpp
 * @brief 4×4 控制网的双三次 Bézier 曲面采样。
 */

#include "bezier_surface.h"

#include <array>

namespace gallery
{
    namespace
    {
        /**
         * @brief 三次 Bernstein 基函数 B0..B3(t)。
         * @param t 参数，通常位于 [0, 1]。
         */
        std::array<float, 4> bernstein(float t)
        {
            const float it = 1.0f - t;
            return {
                it * it * it,
                3.0f * t * it * it,
                3.0f * t * t * it,
                t * t * t
            };
        }

        /**
         * @brief 三次 Bernstein 基函数的导数 d/dt B_i(t)。
         *
         * 用于计算曲面沿 u、v 方向的切向量，进而由叉积得到顶点法线。
         */
        std::array<float, 4> bernsteinDerivative(float t)
        {
            const float it = 1.0f - t;
            return {
                -3.0f * it * it,
                3.0f * it * it - 6.0f * t * it,
                6.0f * t * it - 3.0f * t * t,
                3.0f * t * t
            };
        }

        /**
         * @brief 构造一个曲面三角形。
         *
         * 曲面每个网格顶点同时有一个位置和一个法线，因此三个角点的
         * position 与 normal 索引都使用网格顶点编号 a/b/c；没有纹理坐标。
         */
        Face makeTriangle(int a, int b, int c)
        {
            Face face;
            face.corners.push_back(FaceCorner{ a, a, -1 });
            face.corners.push_back(FaceCorner{ b, b, -1 });
            face.corners.push_back(FaceCorner{ c, c, -1 });
            return face;
        }
    }

    /**
     * @brief 采样 Bézier 曲面并生成带法线的三角形网格。
     *
     * 网格按先 v 后 u 的顺序排列：index(iv, iu) = iv*(samplesU+1)+iu。
     * 每个采样点直接计算位置 S(u,v)、切线 S_u、S_v 和法线 S_u×S_v，
     * 单元按 (a,b,c)+(a,c,d) 拆成两个三角形，绕序与 S_u×S_v 一致。
     * 如果某点切线叉积退化，则使用上方向 (0,1,0) 作为回退法线。
     */
    Mesh buildBezierSurface(const BezierControlNet& controlPoints, int samplesU, int samplesV)
    {
        Mesh mesh;
        if (samplesU < 1 || samplesV < 1)
            return mesh;

        const int stride = samplesU + 1;
        const std::size_t vertexCount =
            static_cast<std::size_t>(samplesU + 1) * static_cast<std::size_t>(samplesV + 1);
        mesh.positions.reserve(vertexCount);
        mesh.normals.reserve(vertexCount);
        mesh.colors.reserve(vertexCount);

        for (int iv = 0; iv <= samplesV; ++iv)
        {
            const float v = static_cast<float>(iv) / static_cast<float>(samplesV);
            const std::array<float, 4> bv = bernstein(v);
            const std::array<float, 4> dbv = bernsteinDerivative(v);

            for (int iu = 0; iu <= samplesU; ++iu)
            {
                const float u = static_cast<float>(iu) / static_cast<float>(samplesU);
                const std::array<float, 4> bu = bernstein(u);
                const std::array<float, 4> dbu = bernsteinDerivative(u);

                Vec3 position{};
                Vec3 tangentU{};
                Vec3 tangentV{};
                // controlPoints[i][j]：i 沿 u，j 沿 v；同时累加位置与两个偏导。
                for (int i = 0; i < 4; ++i)
                {
                    for (int j = 0; j < 4; ++j)
                    {
                        const Vec3& cp = controlPoints[static_cast<std::size_t>(i)]
                                                         [static_cast<std::size_t>(j)];
                        const float basis = bu[static_cast<std::size_t>(i)] *
                                            bv[static_cast<std::size_t>(j)];
                        position = position + cp * basis;

                        const float duBasis = dbu[static_cast<std::size_t>(i)] *
                                              bv[static_cast<std::size_t>(j)];
                        tangentU = tangentU + cp * duBasis;

                        const float dvBasis = bu[static_cast<std::size_t>(i)] *
                                              dbv[static_cast<std::size_t>(j)];
                        tangentV = tangentV + cp * dvBasis;
                    }
                }

                Vec3 normal = normalize(cross(tangentU, tangentV));
                if (length(normal) < 1e-6f)
                    normal = Vec3{ 0.0f, 1.0f, 0.0f };

                mesh.positions.push_back(position);
                mesh.normals.push_back(normal);
                mesh.colors.push_back(Vec3{ 1.0f, 1.0f, 1.0f });
            }
        }

        // 每个参数单元 (u,v) 拆成两个三角形；a/b/c/d 为四角顶点编号。
        for (int iv = 0; iv < samplesV; ++iv)
        {
            for (int iu = 0; iu < samplesU; ++iu)
            {
                const int a = iv * stride + iu;
                const int b = a + 1;
                const int d = a + stride;
                const int c = d + 1;
                mesh.faces.push_back(makeTriangle(a, b, c));
                mesh.faces.push_back(makeTriangle(a, c, d));
            }
        }

        return mesh;
    }
}
