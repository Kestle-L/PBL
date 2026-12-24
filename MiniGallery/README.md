# MiniGallery — 迷你三维展厅 PBL 工程骨架

主题：**方寸微光**

这是按 Visual Studio 2022 「创建新项目 → 空项目」方式建立的 C++ 工程。当前已经完成一层基础功能（数学、相机、帧缓冲/截图、日志、OBJ 加载、法线与 Bézier 曲面、纹理加载/采样）以及一个过程式的 Win32 GDI 主循环；渲染管线、光照/阴影、光追、漫游/交互与实验控制仍是待补模块。`main.cpp` 直接写出 init → while（输入/更新/渲染/显示）→ shutdown，不再创建 Application 对象。

## 打开与编译

1. 用 Visual Studio 2022 打开 `MiniGallery.sln`。
2. 选择 `Debug | x64`（或 `Debug | Win32`）。
3. 按 F5 或「生成 → 生成解决方案」。

工程设置：

- 平台工具集：v143（VS 2022）
- C++ 标准：C++17
- 字符集：Unicode
- 子系统：Console（便于调试输出和 `--exp/--phase` 命令行复跑；窗口已经通过 CreateWindowExW 创建，后续如需隐藏控制台，可改为 Windows 子系统并使用 `WinMain`）
- 已链接 `user32.lib`、`gdi32.lib`，用于当前的 Win32 GDI 窗口和双缓冲显示
- 头文件搜索路径：`include`、`third_party`

## 计划模块与文件对照

| 计划中的模块 | 相关文件 |
| --- | --- |
| 1 场景与资源（OBJ、Bézier、纹理、SceneState） | `mesh.*`、`obj_loader.*`、`bezier_surface.*`、`texture.*`、`scene.*` |
| 2 三维管线与可见性（变换、裁剪、光栅、Z-buffer） | `math3d.h`、`camera.*`、`framebuffer.*`、`renderer.*` |
| 3 光照、纹理与阴影 | `lighting.*`、`shadow.*`、`renderer.*` |
| 4 同相机 CPU 光追 | `raytracer.*` |
| 5 漫游、交互与复现 | `route.*`、`application.*`、`experiment.*`、`logger.*` |
| 入口与主循环 | `main.cpp`（显式循环）、`application.*`（窗口/消息/显示） |

## 目录说明

```text
MiniGallery/
├─ MiniGallery.sln
├─ README.md
└─ MiniGallery/
   ├─ MiniGallery.vcxproj
   ├─ MiniGallery.vcxproj.filters
   ├─ include/          头文件与接口
   ├─ src/              源文件（基础层已实现一部分）
   ├─ assets/
   │  ├─ models/        3 件 OBJ 与后续模型
   │  └─ textures/      棋盘格、纸纹等纹理
   ├─ third_party/      stb_image.h（已从课程样例放入）
   └─ tests/            实验输入、输出与日志说明
```

## 当前状态

已实现的“基础层”：

- `math3d.h`：Vec2/Vec3/Vec4、矩阵乘法、平移/缩放/旋转、`lookAt`、`perspective`（列主序、相机朝 -Z）。
- `camera.cpp`：`viewMatrix()`、`projectionMatrix()`。
- `framebuffer.cpp`：尺寸调整、清屏、带深度测试的写像素、32 位 BMP 输出。
- `logger.cpp`：追加日志、Vec3 格式化。
- `mesh.cpp`：Newell 面法线、面积加权平滑顶点法线。
- `obj_loader.cpp`：读取 v/vt/vn、三角/四边/多边面、负索引、缺失法线时自动生成平滑法线。
- `bezier_surface.cpp`：4×4 控制网、可调采样数的双三次 Bézier 曲面。
- `texture.cpp`：`stb_image.h` 解码、上下翻转、RGBA→0xAARRGGBB、重复环绕的 bilinear 采样。
- `application.cpp` + `main.cpp`：过程式主循环（init → while → input/update/render/present → shutdown）；CreateWindowExW 创建 800×600 客户区窗口；PeekMessage 处理消息与 ESC 退出；GDI 内存 DC 双缓冲按比例显示帧缓冲。当前 `renderFrame()` 先用纯色清屏占位，窗口可正常打开并按 ESC/关闭按钮退出。

仍然留空、需要后续填写：

- `renderFrame()` 内的三维场景渲染调用：等待 `renderer.cpp` 的管线。
- `update()` 内的漫游路线、暂停/回位、实验切换和动画推进。
- 命令行 `--exp / --phase / --out / --mode`、截图模式与实验日志调度。
- `scene.cpp`：基线场景的物体/材质/灯光初始化与 reset。
- `renderer.cpp`：变换、裁剪、光栅化、纹理、Flat/Gouraud/Phong 与阴影合成。
- `lighting.cpp` / `shadow.cpp`：局部光照、灯深度图与深度比较。
- `raytracer.cpp`：S 快照主射线、求交与一次镜面弹射。
- `route.cpp`：漫游采样、暂停/回位与二维叠层。
- `experiment.cpp`：E1/E2/E3 的基线与证据记录。

## 课程代码复用情况

已按课程约定完成的部分：

- 数学：参考课程 `math3d.h` / `transform.h` 的列主序与 `lookAt` / `perspective` 约定，本项目内实现。
- OBJ 与 Bézier：本项目的 `obj_loader.cpp`、`bezier_surface.cpp` 已建立同样的面/角点与 4×4 控制网结构。
- 纹理：已接入 `stb_image.h`（单头文件第三方库）。
- 窗口：已用 Win32 GDI 实现最小窗口、消息循环和双缓冲显示；鼠标/键盘热键尚未接入。

后续仍建议从已有 `SoftwareRenderer` 工程接进来的部分：

- `renderer.cpp` 的齐次裁剪、属性插值、扫描填充与 Z-buffer。
- 光照/阴影的课程实现方式（本项目 `lighting.*`、`shadow.*` 仍是空接口）。
- `--screenshot` 像素输出和实验证据文件组织。

## 下一步建议

1. 补 `scene.cpp`：把 W、#4、#6、#8、L 和 3 件 OBJ 的基线状态搭起来。
2. 补 `renderer.cpp`：先出彩色/深度图，再对照 E1 的裁剪 UV。
3. 补 `lighting.cpp` / `shadow.cpp`，完成 E2；最后做 `raytracer.cpp` 的 E3。
4. 在 `processInput()` / `update()` 中接入鼠标键盘热键、路线暂停和实验复跑。
