/**
 * @file texture.cpp
 * @brief 纹理解码（stb_image）、像素格式转换与双线性采样。
 */

#include "texture.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

// stb_image 的实现只在本编译单元展开一次；其他文件只包含头文件即可。
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace gallery
{
    namespace
    {
        /**
         * @brief 把任意整数索引包裹到 [0, size) 区间。
         *
         * 用于纹理重复（repeat）寻址：-1 会变成 size-1，size 会变成 0。
         */
        int wrapIndex(int value, int size)
        {
            int result = value % size;
            if (result < 0)
                result += size;
            return result;
        }

        /**
         * @brief 对两个 0xAARRGGBB 颜色做逐通道线性插值。
         * @param t 插值因子，内部会夹到 [0, 1]。
         * @return 各通道四舍五入后重新打包的不透明/半透明颜色。
         */
        std::uint32_t lerpColor(std::uint32_t a, std::uint32_t b, float t)
        {
            const float u = std::clamp(t, 0.0f, 1.0f);

            const float ar = static_cast<float>((a >> 16) & 0xFFu);
            const float ag = static_cast<float>((a >> 8) & 0xFFu);
            const float ab = static_cast<float>(a & 0xFFu);
            const float aa = static_cast<float>((a >> 24) & 0xFFu);

            const float br = static_cast<float>((b >> 16) & 0xFFu);
            const float bg = static_cast<float>((b >> 8) & 0xFFu);
            const float bb = static_cast<float>(b & 0xFFu);
            const float ba = static_cast<float>((b >> 24) & 0xFFu);

            const auto mix = [u](float x, float y) -> std::uint32_t
            {
                return static_cast<std::uint32_t>(std::clamp(x + (y - x) * u + 0.5f, 0.0f, 255.0f));
            };

            return (mix(aa, ba) << 24) |
                   (mix(ar, br) << 16) |
                   (mix(ag, bg) << 8) |
                   mix(ab, bb);
        }
    }

    /**
     * @brief 用 stb_image 解码图片并转换为内部 RGBA 像素格式。
     *
     * 固定按 4 通道读取；随后把每个像素的 rgba 字节重新打包为 0xAARRGGBB。
     * stbi_set_flip_vertically_on_load(1) 让解码结果以下方为 v=0，匹配
     * 本项目“v 向上”的纹理坐标约定。加载结束会释放 stb_image 的临时缓冲。
     */
    bool Texture2D::loadFromFile(const std::string& path)
    {
        stbi_set_flip_vertically_on_load(1);

        int loadedWidth = 0;
        int loadedHeight = 0;
        int loadedChannels = 0;
        stbi_uc* rgba = stbi_load(
            path.c_str(),
            &loadedWidth,
            &loadedHeight,
            &loadedChannels,
            4);
        if (!rgba || loadedWidth <= 0 || loadedHeight <= 0)
        {
            if (rgba)
                stbi_image_free(rgba);
            return false;
        }

        width = loadedWidth;
        height = loadedHeight;
        pixels.resize(static_cast<std::size_t>(width) * static_cast<std::size_t>(height));

        for (std::size_t i = 0; i < pixels.size(); ++i)
        {
            const std::uint32_t r = rgba[i * 4 + 0];
            const std::uint32_t g = rgba[i * 4 + 1];
            const std::uint32_t b = rgba[i * 4 + 2];
            const std::uint32_t a = rgba[i * 4 + 3];
            pixels[i] = (a << 24) | (r << 16) | (g << 8) | b;
        }

        stbi_image_free(rgba);
        return true;
    }

    /**
     * @brief 重复环绕 + 双线性过滤采样。
     *
     * 先把 u/v 的小数部分映射到像素中心坐标系：
     *   x = u*width - 0.5, y = v*height - 0.5。
     * 再取左下、右下、左上、右上四个 texel，在水平方向插值两次，最后
     * 在垂直方向插值。由于 loadFromFile 已翻转图像，v 增大对应图像向上。
     */
    std::uint32_t Texture2D::sample(float u, float v) const
    {
        if (width <= 0 || height <= 0 || pixels.empty())
            return 0xFF000000u;

        if (!std::isfinite(u) || !std::isfinite(v))
            return pixels.front();

        const float wrappedU = u - std::floor(u);
        const float wrappedV = v - std::floor(v);
        const float x = wrappedU * static_cast<float>(width) - 0.5f;
        const float y = wrappedV * static_cast<float>(height) - 0.5f;

        const int x0 = static_cast<int>(std::floor(x));
        const int y0 = static_cast<int>(std::floor(y));
        const float tx = x - static_cast<float>(x0);
        const float ty = y - static_cast<float>(y0);

        const int x1 = wrapIndex(x0 + 1, width);
        const int y1 = wrapIndex(y0 + 1, height);
        const int xa = wrapIndex(x0, width);
        const int ya = wrapIndex(y0, height);

        const auto texel = [this](int px, int py) -> std::uint32_t
        {
            return pixels[static_cast<std::size_t>(py) * width + static_cast<std::size_t>(px)];
        };

        const std::uint32_t c00 = texel(xa, ya);
        const std::uint32_t c10 = texel(x1, ya);
        const std::uint32_t c01 = texel(xa, y1);
        const std::uint32_t c11 = texel(x1, y1);

        const std::uint32_t top = lerpColor(c00, c10, tx);
        const std::uint32_t bottom = lerpColor(c01, c11, tx);
        return lerpColor(top, bottom, ty);
    }
}
