#pragma once

#include <string>

#include "mesh.h"

namespace gallery
{
    /**
     * @brief 读取 OBJ 几何并保留“面 + 角点属性”的结构。
     *
     * 支持：
     * - 顶点 v、纹理坐标 vt、法线 vn；
     * - 面角点形式 v、v/vt、v/vn、v/vt/vn；
     * - 三角形、四边形及任意多边形；
     * - 正索引（1 起）与负索引（相对当前数组末尾）。
     *
     * 不解析 MTL、材质名、平滑组与顶点颜色。若整个文件没有 vn，则调用
     * computeSmoothNormals() 生成平滑法线；若文件已有 vn，则保持原索引。
     * 读取失败、出现非法索引或没有任何面时返回 false，且不修改 outMesh；
     * 成功时把临时结果移动到 outMesh。
     *
     * @param path     OBJ 文件路径。
     * @param outMesh  输出网格；仅在成功时被覆盖。
     * @return 成功解析至少一个合法面时返回 true。
     */
    bool loadObj(const std::string& path, Mesh& outMesh);
}
