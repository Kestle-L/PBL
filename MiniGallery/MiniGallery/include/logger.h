#pragma once

#include <string>

#include "math3d.h"

namespace gallery
{
    /**
     * @brief 向文本日志末尾追加一行。
     * @param path 日志文件路径；文件不存在时会创建。
     * @param line 要写入的内容；若末尾没有换行符则自动补一个。
     * @return 打开文件或写入失败时返回 false。
     */
    bool appendLogLine(const std::string& path, const std::string& line);

    /**
     * @brief 把三维向量格式化为 "(x, y, z)"。
     * @return 三个分量各保留 3 位小数，便于实验日志对比。
     */
    std::string formatVec3(const Vec3& value);
}
