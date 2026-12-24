/**
 * @file application.cpp
 * @brief Win32 GDI 窗口、消息处理、帧缓冲显示与逐帧入口的实现。
 *
 * 该模块不再包含 Application 类；它向 main.cpp 暴露自由函数。
 * main() 负责写 init -> while (running) -> input/update/render/present -> shutdown
 * 的主循环，本文件负责循环中每个函数的具体实现。
 */

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "application.h"

#include <algorithm>

#include "config.h"
#include "framebuffer.h"

namespace gallery
{
    namespace
    {
        constexpr wchar_t kWindowClassName[] = L"MiniGalleryWindowClass";
        constexpr wchar_t kWindowTitle[] = L"MiniGallery — 方寸微光（ESC 关闭）";

        HWND g_window = nullptr;
        HINSTANCE g_instance = nullptr;
        bool g_running = false;

        // 逻辑帧缓冲；窗口中显示的始终是它的等比缩放结果。
        Framebuffer g_framebuffer;

        // 双缓冲显示资源：内存 DC + 与其兼容的位图。
        HDC g_backDc = nullptr;
        HBITMAP g_backBitmap = nullptr;
        HGDIOBJ g_oldBitmap = nullptr;
        int g_backWidth = 0;
        int g_backHeight = 0;

        // 保存按键状态，供后续移动相机、暂停路线和切换光照模式使用。
        bool g_keys[256] = {};

        /**
         * @brief 释放双缓冲显示资源，并恢复内存 DC 原来的位图。
         */
        void releaseBackBuffer()
        {
            if (g_backDc)
            {
                if (g_oldBitmap)
                {
                    SelectObject(g_backDc, g_oldBitmap);
                    g_oldBitmap = nullptr;
                }
                DeleteDC(g_backDc);
                g_backDc = nullptr;
            }
            if (g_backBitmap)
            {
                DeleteObject(g_backBitmap);
                g_backBitmap = nullptr;
            }
            g_backWidth = 0;
            g_backHeight = 0;
        }

        /**
         * @brief 确保内存 DC 和兼容位图与当前客户区尺寸一致。
         * @param targetDc 用于创建兼容 DC/位图的窗口 DC。
         * @param width    客户区宽度。
         * @param height   客户区高度。
         * @return 资源创建失败时返回 false。
         */
        bool ensureBackBuffer(HDC targetDc, int width, int height)
        {
            if (g_backDc && g_backBitmap &&
                g_backWidth == width && g_backHeight == height)
            {
                return true;
            }

            releaseBackBuffer();

            g_backDc = CreateCompatibleDC(targetDc);
            if (!g_backDc)
                return false;

            g_backBitmap = CreateCompatibleBitmap(targetDc, width, height);
            if (!g_backBitmap)
            {
                releaseBackBuffer();
                return false;
            }

            g_oldBitmap = SelectObject(g_backDc, g_backBitmap);
            if (!g_oldBitmap || g_oldBitmap == HGDI_ERROR)
            {
                releaseBackBuffer();
                return false;
            }

            g_backWidth = width;
            g_backHeight = height;
            return true;
        }

        /**
         * @brief 把逻辑帧缓冲绘制到指定 HDC。
         *
         * 处理流程：
         * 1. 用内存 DC 清成黑色；
         * 2. 按客户区尺寸计算保持 4:3 比例的居中目标矩形；
         * 3. 把 32 位 BGRA 帧缓冲通过 StretchDIBits() 拉伸到内存 DC；
         * 4. 一次性 BitBlt() 到窗口 DC，减少闪烁。
         */
        void blitFramebuffer(HDC targetDc)
        {
            if (!targetDc || !g_framebuffer.width || !g_framebuffer.height)
                return;

            RECT clientRect{};
            if (!GetClientRect(g_window, &clientRect))
                return;

            const int clientWidth = clientRect.right - clientRect.left;
            const int clientHeight = clientRect.bottom - clientRect.top;
            if (clientWidth <= 0 || clientHeight <= 0)
                return;

            if (!ensureBackBuffer(targetDc, clientWidth, clientHeight))
                return;

            const RECT clearRect{ 0, 0, clientWidth, clientHeight };
            FillRect(
                g_backDc,
                &clearRect,
                static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));

            const float scale = std::min(
                static_cast<float>(clientWidth) / static_cast<float>(g_framebuffer.width),
                static_cast<float>(clientHeight) / static_cast<float>(g_framebuffer.height));
            const int drawWidth = std::max(
                1,
                static_cast<int>(static_cast<float>(g_framebuffer.width) * scale + 0.5f));
            const int drawHeight = std::max(
                1,
                static_cast<int>(static_cast<float>(g_framebuffer.height) * scale + 0.5f));
            const int drawX = (clientWidth - drawWidth) / 2;
            const int drawY = (clientHeight - drawHeight) / 2;

            BITMAPINFO bitmapInfo{};
            bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bitmapInfo.bmiHeader.biWidth = g_framebuffer.width;
            bitmapInfo.bmiHeader.biHeight = -g_framebuffer.height; // 自顶向下，匹配帧缓冲
            bitmapInfo.bmiHeader.biPlanes = 1;
            bitmapInfo.bmiHeader.biBitCount = 32;
            bitmapInfo.bmiHeader.biCompression = BI_RGB;

            SetStretchBltMode(g_backDc, HALFTONE);
            SetBrushOrgEx(g_backDc, 0, 0, nullptr);
            StretchDIBits(
                g_backDc,
                drawX,
                drawY,
                drawWidth,
                drawHeight,
                0,
                0,
                g_framebuffer.width,
                g_framebuffer.height,
                g_framebuffer.color.data(),
                &bitmapInfo,
                DIB_RGB_COLORS,
                SRCCOPY);

            BitBlt(
                targetDc,
                0,
                0,
                clientWidth,
                clientHeight,
                g_backDc,
                0,
                0,
                SRCCOPY);
        }

        /**
         * @brief 处理窗口过程消息。
         *
         * 本阶段只实现关闭、重绘、ESC 和按键状态记录；鼠标、相机移动和实验
         * 热键将在后续管线接通时处理。
         */
        LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
        {
            switch (message)
            {
            case WM_CLOSE:
                g_running = false;
                DestroyWindow(window);
                return 0;

            case WM_DESTROY:
                g_window = nullptr;
                PostQuitMessage(0);
                return 0;

            case WM_ERASEBKGND:
                // 由双缓冲的 blitFramebuffer() 负责整块绘制，禁止系统擦背景。
                return 1;

            case WM_PAINT:
            {
                PAINTSTRUCT paint{};
                const HDC paintDc = BeginPaint(window, &paint);
                blitFramebuffer(paintDc);
                EndPaint(window, &paint);
                return 0;
            }

            case WM_KEYDOWN:
                if (wParam == VK_ESCAPE)
                {
                    g_running = false;
                    PostMessageW(window, WM_CLOSE, 0, 0);
                }
                else if (wParam < sizeof(g_keys) / sizeof(g_keys[0]))
                {
                    g_keys[wParam] = true;
                }
                return 0;

            case WM_KEYUP:
                if (wParam < sizeof(g_keys) / sizeof(g_keys[0]))
                    g_keys[wParam] = false;
                return 0;

            default:
                return DefWindowProcW(window, message, wParam, lParam);
            }
        }
    }

    bool initializeApplication(int argc, char** argv)
    {
        (void)argc;
        (void)argv;

        // 先准备逻辑帧缓冲，保证窗口第一次 WM_PAINT 就有内容可显示。
        resizeFramebuffer(g_framebuffer, kWindowWidth, kWindowHeight);
        clearFramebuffer(g_framebuffer, 0xFF1E2430u, 1.0f);

        g_instance = GetModuleHandleW(nullptr);
        if (!g_instance)
            return false;

        WNDCLASSEXW windowClass{};
        windowClass.cbSize = sizeof(windowClass);
        windowClass.style = CS_HREDRAW | CS_VREDRAW;
        windowClass.lpfnWndProc = windowProc;
        windowClass.hInstance = g_instance;
        windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        windowClass.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
        windowClass.hIconSm = windowClass.hIcon;
        windowClass.lpszClassName = kWindowClassName;

        if (!RegisterClassExW(&windowClass))
        {
            if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
                return false;
        }

        const DWORD style = WS_OVERLAPPEDWINDOW;
        RECT windowRect{ 0, 0, kWindowWidth, kWindowHeight };
        AdjustWindowRectEx(&windowRect, style, FALSE, 0);

        g_window = CreateWindowExW(
            0,
            kWindowClassName,
            kWindowTitle,
            style,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            windowRect.right - windowRect.left,
            windowRect.bottom - windowRect.top,
            nullptr,
            nullptr,
            g_instance,
            nullptr);
        if (!g_window)
            return false;

        g_running = true;
        ShowWindow(g_window, SW_SHOW);
        UpdateWindow(g_window);
        return true;
    }

    bool isApplicationRunning()
    {
        return g_running;
    }

    void processInput()
    {
        MSG message{};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
        {
            if (message.message == WM_QUIT)
            {
                g_running = false;
                break;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }

    void update(float deltaSeconds)
    {
        // TODO: 在这里接入漫游路线、暂停/回位、实验切换与动画推进。
        (void)deltaSeconds;
    }

    void renderFrame()
    {
        if (g_framebuffer.width <= 0 || g_framebuffer.height <= 0)
            return;

        // TODO: 替换为 Renderer::renderScene()；目前用纯色清屏作为窗口测试画面。
        clearFramebuffer(g_framebuffer, 0xFF1E2430u, 1.0f);
    }

    void presentFrame()
    {
        if (!g_window || !IsWindow(g_window))
            return;

        const HDC windowDc = GetDC(g_window);
        if (!windowDc)
            return;

        blitFramebuffer(windowDc);
        ReleaseDC(g_window, windowDc);
    }

    void shutdownApplication()
    {
        g_running = false;

        if (g_window && IsWindow(g_window))
            DestroyWindow(g_window);
        g_window = nullptr;

        releaseBackBuffer();

        if (g_instance)
        {
            UnregisterClassW(kWindowClassName, g_instance);
            g_instance = nullptr;
        }
    }
}
