/**
 * @file mesh.cpp
 * @brief 网格面法线与平滑顶点法线的计算。
 */

#include "mesh.h"

namespace gallery
{
    namespace
    {
        /**
         * @brief 计算未归一化的 Newell 面法线。
         * 返回向量长度约等于多边形面积的两倍，因此可以直接用来做面积加权：
         * 面积越大的面对共享位置法线的贡献越大。索引非法时返回零向量。
         */
        Vec3 newellNormal(const Mesh& mesh, const Face& face)
        {
            if (face.corners.size() < 3)
                return Vec3{};

            Vec3 normal{};
            const std::size_t count = face.corners.size();
            for (std::size_t i = 0; i < count; ++i)
            {
                const int indexA = face.corners[i].position;
                const int indexB = face.corners[(i + 1) % count].position;
                if (indexA < 0 || indexB < 0 ||
                    static_cast<std::size_t>(indexA) >= mesh.positions.size() ||
                    static_cast<std::size_t>(indexB) >= mesh.positions.size())
                {
                    return Vec3{};
                }

                const Vec3& a = mesh.positions[static_cast<std::size_t>(indexA)];
                const Vec3& b = mesh.positions[static_cast<std::size_t>(indexB)];

                // Newell 公式按边的贡献累加，闭合成多边形的三个分量即为法线。
                normal.x += (a.y - b.y) * (a.z + b.z);
                normal.y += (a.z - b.z) * (a.x + b.x);
                normal.z += (a.x - b.x) * (a.y + b.y);
            }
            return normal;
        }
    }

    /**
     * @brief 返回归一化的 Newell 面法线；退化面返回零向量。
     */
    Vec3 computeFaceNormal(const Mesh& mesh, const Face& face)
    {
        return normalize(newellNormal(mesh, face));
    }

    /**
     * @brief 重算平滑法线，并让每个角点引用其位置索引对应的法线。
     *
     * 流程：
     * 1. 每个位置先分配一个零向量；
     * 2. 每个面的未归一化 Newell 法线累加到其所有角点的位置上；
     * 3. 对每个位置法线做归一化；
     * 4. 把角点的 normal 索引设为 position 索引。
     */
    void computeSmoothNormals(Mesh& mesh)
    {
        mesh.normals.assign(mesh.positions.size(), Vec3{});

        for (const Face& face : mesh.faces)
        {
            const Vec3 faceNormal = newellNormal(mesh, face);
            for (const FaceCorner& corner : face.corners)
            {
                if (corner.position < 0 ||
                    static_cast<std::size_t>(corner.position) >= mesh.normals.size())
                {
                    continue;
                }
                Vec3& accumulated = mesh.normals[static_cast<std::size_t>(corner.position)];
                accumulated = accumulated + faceNormal;
            }
        }

        for (Vec3& normal : mesh.normals)
            normal = normalize(normal);

        // 一个位置只存一条平滑法线；共位置的各个角点都引用它。
        for (Face& face : mesh.faces)
        {
            for (FaceCorner& corner : face.corners)
            {
                corner.normal = corner.position;
            }
        }
    }
}
