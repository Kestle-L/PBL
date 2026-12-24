#pragma once

namespace gallery
{
    /**
     * @brief MiniGallery 的窗口平台与主循环接口。
     *
     * 这里不再封装成 Application 类，而是提供一组自由函数：
     * main() 负责写循环，本模块负责窗口、消息、输入、显示和资源回收。
     *
     * 典型调用顺序：
     * initializeApplication() -> 循环调用 processInput/update/renderFrame/
     * presentFrame() -> shutdownApplication()。
     */

    /**
     * @brief 创建 Win32 GDI 窗口并初始化 800×600 帧缓冲。
     * @param argc 命令行参数个数（预留给后续 --exp / --phase 等参数）。
     * @param argv 命令行参数字符串数组。
     * @return 窗口或帧缓冲初始化失败时返回 false。
     */
    bool initializeApplication(int argc, char** argv);

    /**
     * @brief 查询主循环是否应当继续。
     * @return 窗口尚未关闭时为 true。
     */
    bool isApplicationRunning();

    /**
     * @brief 处理当前线程窗口消息并更新键盘状态。
     *
     * 使用 PeekMessage 非阻塞抽取消息，因此不会卡在等待消息处；
     * ESC 或关闭窗口会把运行标记设为 false。
     */
    void processInput();

    /**
     * @brief 每帧逻辑更新入口。
     * @param deltaSeconds 距离上一帧的秒数，后续用于路线、动画和实验状态更新。
     */
    void update(float deltaSeconds);

    /**
     * @brief 每帧三维渲染入口。
     *
     * 当前先清空帧缓冲，为占位画面；后续由 Renderer 的渲染调用替换。
     */
    void renderFrame();

    /**
     * @brief 把帧缓冲通过 GDI 显示到窗口客户区。
     *
     * 采用内存 DC 做双缓冲，并按客户区大小等比居中缩放。
     */
    void presentFrame();

    /**
     * @brief 结束主循环并释放窗口、GDI 和帧缓冲资源。
     */
    void shutdownApplication();
}
