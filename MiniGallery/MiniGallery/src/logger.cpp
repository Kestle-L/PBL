/**
 * @file logger.cpp
 * @brief 实验日志的最小文本写入与向量格式化工具。
 */

#include "logger.h"

#include <fstream>
#include <iomanip>
#include <sstream>

namespace gallery
{
    /**
     * @brief 以追加模式写入一行日志。
     *
     * 如果调用者传入的 line 已经以 '\n' 结尾，不会再额外添加；这样
     * 多行块和逐行写入两种调用方式都能得到一致的文件内容。
     */
    bool appendLogLine(const std::string& path, const std::string& line)
    {
        std::ofstream output(path, std::ios::app);
        if (!output)
            return false;

        output << line;
        if (line.empty() || line.back() != '\n')
            output << '\n';
        return output.good();
    }

    /**
     * @brief 将 Vec3 写成固定三位小数的紧凑字符串。
     *
     * 例如 (1.25, -2, 0.5) 会变成 "(1.250, -2.000, 0.500)"。
     */
    std::string formatVec3(const Vec3& value)
    {
        std::ostringstream output;
        output << std::fixed << std::setprecision(3)
               << "(" << value.x << ", " << value.y << ", " << value.z << ")";
        return output.str();
    }
}
