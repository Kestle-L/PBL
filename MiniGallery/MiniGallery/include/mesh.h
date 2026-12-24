#pragma once

#include <vector>

#include "math3d.h"

namespace gallery
{
    struct FaceCorner
    {
        int position = -1;
        int normal = -1;
        int texcoord = -1;
    };

    /// 一个多边形面，按顶点绕序保存若干角点。
    struct Face
    {
        std::vector<FaceCorner> corners;
    };

    /**
     * @brief 保留“面 + 角点属性”的网格数据。
     * positions/normals/texcoords/colors 为共享顶点属性数组；faces 中的
     * 每个角点独立索引这些数组。Bézier 曲面生成时每个网格顶点只对应一个
     * 位置和一个法线，因此其角点索引相同；OBJ 中若提供 vn/vt，则保持原索引。
     */
    struct Mesh
    {
        std::vector<Vec3> positions;
        std::vector<Vec3> normals;
        std::vector<Vec2> texcoords;
        std::vector<Vec3> colors;
        std::vector<Face> faces;
    };

    /**
     * @brief 用 Newell 方法计算一个多边形面的法线。
     * Newell 法线对非严格共面的四边形更稳定；返回值已归一化。面角点少于 3 个、
     * 索引非法或所有点共线（叉积为零）时返回零向量。
     */
    Vec3 computeFaceNormal(const Mesh& mesh, const Face& face);

    /**
     * @brief 按位置合并、面积加权地重算平滑顶点法线。
     * 对每个面计算未归一化的 Newell 法线（长度与面积相关），累加到该面每个
     * 角点的位置索引上，最后做一次 normalize。结束后 normals 的大小等于
     * positions.size()，所有面角点的 normal 字段被改写为对应的位置索引。
     * 该函数适合处理没有提供 vn 的 OBJ；若需要硬边或保留原 vn，应使用其他流程。
     */
    void computeSmoothNormals(Mesh& mesh);
}
