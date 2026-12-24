/**
 * @file framebuffer.cpp
 * @brief 软件帧缓冲的基础操作与 32 位 BMP 输出。
 */

#include "framebuffer.h"

#include <algorithm>
#include <cstdint>
#include <fstream>

namespace gallery
{
    namespace
    {
#pragma pack(push, 1)
        /**
         * @brief BMP 14 字节文件头（禁止结构体对齐填充）。
         */
        struct BmpFileHeader
        {
            std::uint16_t type;
            std::uint32_t size;
            std::uint16_t reserved1;
            std::uint16_t reserved2;
            std::uint32_t offset;
        };

        /**
         * @brief BMP 40 字节信息头（Windows BITMAPINFOHEADER）。
         */
        struct BmpInfoHeader
        {
            std::uint32_t size;
            std::int32_t width;
            std::int32_t height;
            std::uint16_t planes;
            std::uint16_t bitCount;
            std::uint32_t compression;
            std::uint32_t imageSize;
            std::int32_t xPixelsPerMeter;
            std::int32_t yPixelsPerMeter;
            std::uint32_t colorsUsed;
            std::uint32_t colorsImportant;
        };
#pragma pack(pop)
    }

    /**
     * @brief 重新分配颜色与深度缓冲。
     * width/height 小于 0 时归一化为 0。颜色和深度都按 width*height
     * 分配；颜色初始化为不透明黑，深度初始化为 1.0。
     */
    void resizeFramebuffer(Framebuffer& framebuffer, int width, int height)
    {
        framebuffer.width = (width > 0) ? width : 0;
        framebuffer.height = (height > 0) ? height : 0;
        framebuffer.color.assign(
            static_cast<std::size_t>(framebuffer.width) * static_cast<std::size_t>(framebuffer.height),
            0xFF000000u);
        framebuffer.depth.assign(framebuffer.color.size(), 1.0f);
    }

    /**
     * @brief 用指定颜色/深度覆盖整个帧缓冲，不做尺寸分配。
     * 调用前需要先用 resizeFramebuffer() 分配；本函数只按现有大小填充。
     */
    void clearFramebuffer(Framebuffer& framebuffer, std::uint32_t color, float depth)
    {
        std::fill(framebuffer.color.begin(), framebuffer.color.end(), color);
        std::fill(framebuffer.depth.begin(), framebuffer.depth.end(), depth);
    }

    /**
     * @brief 边界检查后进行可选深度测试并写入像素。
     * 深度测试使用 "depth >= 当前深度则丢弃" 的规则；覆盖 overlay 时
     * 可传 depthTest=false。越界坐标会被静默忽略，不修改缓冲。
     */
    void setPixel(
        Framebuffer& framebuffer,
        int x,
        int y,
        std::uint32_t color,
        float depth,
        bool depthTest)
    {
        if (x < 0 || y < 0 || x >= framebuffer.width || y >= framebuffer.height)
            return;

        const std::size_t index = static_cast<std::size_t>(y) * framebuffer.width + x;
        if (depthTest && depth >= framebuffer.depth[index])
            return;

        framebuffer.color[index] = color;
        framebuffer.depth[index] = depth;
    }

    /**
     * @brief 输出 32 位、自顶向下的 BMP 图像。
     * 由于帧缓冲的 0xAARRGGBB 在小端机器上按字节排列正好是 B、G、R、A，
     * 可以直接把 color 缓冲作为 32 位 BI_RGB 位图的像素区写出。
     */
    bool saveBmp(const Framebuffer& framebuffer, const std::string& path)
    {
        if (framebuffer.width <= 0 || framebuffer.height <= 0)
            return false;
        if (framebuffer.color.size() != static_cast<std::size_t>(framebuffer.width) * framebuffer.height)
            return false;

        const std::uint32_t imageSize =
            static_cast<std::uint32_t>(framebuffer.width) *
            static_cast<std::uint32_t>(framebuffer.height) * 4u;
        const std::uint32_t offset = sizeof(BmpFileHeader) + sizeof(BmpInfoHeader);

        BmpFileHeader fileHeader{};
        fileHeader.type = 0x4D42u; // 'BM'
        fileHeader.size = offset + imageSize;
        fileHeader.offset = offset;

        BmpInfoHeader infoHeader{};
        infoHeader.size = sizeof(BmpInfoHeader);
        infoHeader.width = framebuffer.width;
        infoHeader.height = -framebuffer.height; // 负高度：自顶向下，和帧缓冲行序一致
        infoHeader.planes = 1;
        infoHeader.bitCount = 32;
        infoHeader.compression = 0; // BI_RGB
        infoHeader.imageSize = imageSize;

        std::ofstream output(path, std::ios::binary);
        if (!output)
            return false;

        output.write(reinterpret_cast<const char*>(&fileHeader), sizeof(fileHeader));
        output.write(reinterpret_cast<const char*>(&infoHeader), sizeof(infoHeader));
        output.write(
            reinterpret_cast<const char*>(framebuffer.color.data()),
            static_cast<std::streamsize>(imageSize));
        return output.good();
    }
}
