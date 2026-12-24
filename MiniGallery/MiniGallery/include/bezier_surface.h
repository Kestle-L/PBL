#pragma once

#include <array>

#include "mesh.h"

namespace gallery
{
    /**
     * @brief 4×4 双三次 Bézier 控制网。
     *
     * controlPoints[i][j] 中 i 对应参数 u，j 对应参数 v；数组元素是控制点
     * 的世界坐标。曲面上的点为 Σ B_i(u) B_j(v) P_ij。
     */
    using BezierControlNet = std::array<std::array<Vec3, 4>, 4>;

    /**
     * @brief 对双三次 Bézier 曲面采样并三角化。
     *
     * @param controlPoints 4×4 控制网。
     * @param samplesU      u 方向分段数（不是顶点数），至少为 1。
     * @param samplesV      v 方向分段数（不是顶点数），至少为 1。
     * @return 网格包含 (samplesU+1)*(samplesV+1) 个顶点和
     *         2*samplesU*samplesV 个三角形。法线由 P_u × P_v 计算；
     *         每个顶点的颜色为白色，不设置纹理坐标。参数非法时返回空网格。
     *
     * 默认采样 12×8 可得到 13×9=117 个顶点、192 个三角形。
     */
    Mesh buildBezierSurface(const BezierControlNet& controlPoints, int samplesU, int samplesV);
}
