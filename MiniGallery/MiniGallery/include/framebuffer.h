#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace gallery
{
    /**
     * @brief CPU 颜色 + 深度缓冲。
     *
     * color 使用 0xAARRGGBB 打包格式；depth 为深度值，约定越小越靠近相机。
     * 图像坐标原点在左上角，y 向下增长。
     */
    struct Framebuffer
    {
        int width = 0;
        int height = 0;
        std::vector<std::uint32_t> color;
        std::vector<float> depth;
    };

    /**
     * @brief 重新分配帧缓冲。
     * @param width  新宽度，小于等于 0 时视为空帧缓冲。
     * @param height 新高度，小于等于 0 时视为空帧缓冲。
     * @note 原颜色和深度内容会被丢弃；颜色清为不透明黑，深度清为 1.0。
     */
    void resizeFramebuffer(Framebuffer& framebuffer, int width, int height);

    /**
     * @brief 用指定颜色和深度清空整个帧缓冲。
     * @param color 颜色，默认不透明黑 0xFF000000。
     * @param depth 深度，默认 1.0（最远）。
     */
    void clearFramebuffer(
        Framebuffer& framebuffer,
        std::uint32_t color = 0xFF000000u,
        float depth = 1.0f);

    /**
     * @brief 向帧缓冲写入一个像素。
     * @param x       图像列坐标，越界时直接忽略。
     * @param y       图像行坐标，越界时直接忽略。
     * @param color   0xAARRGGBB 颜色。
     * @param depth   该像素的深度值，越小越近。
     * @param depthTest 为 true 时仅在 depth 小于当前深度时写入；
     *                  为 false 时无条件覆盖（适合叠加调试信息）。
     */
    void setPixel(
        Framebuffer& framebuffer,
        int x,
        int y,
        std::uint32_t color,
        float depth,
        bool depthTest = true);

    /**
     * @brief 将帧缓冲保存为 32 位 BMP 文件。
     *
     * 文件采用自顶向下存储，BI_RGB 未压缩格式；像素顺序与内存中的小端
     * 0xAARRGGBB 一致。宽高非法或文件写入失败时返回 false。
     */
    bool saveBmp(const Framebuffer& framebuffer, const std::string& path);
}
