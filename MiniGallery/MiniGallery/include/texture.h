#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace gallery
{
    /**
     * @brief CPU 纹理对象。
     *
     * 像素按行主序保存，格式为 0xAARRGGBB；图像坐标原点在左上角。
     * loadFromFile() 会把图像翻转，使纹理坐标 v=0 指向图像底部，和计划书
     * “u 向右、v 向上”的约定一致。
     */
    class Texture2D
    {
    public:
        int width = 0;
        int height = 0;
        std::vector<std::uint32_t> pixels;

        /**
         * @brief 用 stb_image 从文件加载 RGBA 纹理。
         * @param path 图片路径，支持 stb_image 支持的常见格式（BMP/PNG/JPG 等）。
         * @return 解码失败或尺寸非法时返回 false，并保持原纹理不变。
         */
        bool loadFromFile(const std::string& path);

        /**
         * @brief 在 (u, v) 处执行双线性采样。
         * @param u 水平纹理坐标，通常为 [0, 1]；超出范围按重复环绕处理。
         * @param v 垂直纹理坐标，0 对应翻转后的底部；超出范围按重复环绕处理。
         * @return 0xAARRGGBB 颜色；纹理为空时返回不透明黑，坐标非有限值时
         *         返回第一个像素。
         */
        std::uint32_t sample(float u, float v) const;
    };
}
