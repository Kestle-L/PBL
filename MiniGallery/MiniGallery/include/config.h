#pragma once

namespace gallery
{
    // 画面与离线光追分辨率（计划：交互 800×600，CPU 光追 320×240）。
    inline constexpr int kWindowWidth = 800;
    inline constexpr int kWindowHeight = 600;
    inline constexpr int kRayWidth = 320;
    inline constexpr int kRayHeight = 240;

    inline constexpr int kShadowMapSize = 512;
    inline constexpr float kCameraFovYDeg = 55.0f;
    inline constexpr float kCameraNear = 0.25f;
    inline constexpr float kCameraFar = 30.0f;
    inline constexpr float kShadowBias = 0.05f;
    inline constexpr float kLightHalfAngleDeg = 30.0f;

    inline constexpr int kBezierControlPoints = 4;
    inline constexpr int kBezierDefaultSamplesU = 12;
    inline constexpr int kBezierDefaultSamplesV = 8;

    // 对象编号沿用计划书（图 1 与表 1-1）。
    enum class ObjectId : int
    {
        None = 0,
        ExhibitA = 1,     // OBJ「叠」
        ExhibitB = 2,     // OBJ「弧」
        ExhibitC = 3,     // OBJ「微光」（E3 视野外目标）
        Blocker = 4,      // 可移动挡光块
        ReceiverWall = 5, // W 接影墙
        FreeformBench = 6,// Bézier 自由曲面展台
        Environment = 7,  // 地面 / 后墙
        Mirror = 8        // M 镜面
    };

    enum class ShadingMode
    {
        Flat = 0,
        Gouraud = 1,
        Phong = 2
    };

    enum class ExperimentId
    {
        None = 0,
        GeometryAndTexture = 1,      // E1：相机移动 / 近平面裁剪
        CameraLightVisibility = 2,   // E2：相机与灯光可见性
        IndirectLight = 3            // E3：一次间接光（镜面）
    };

    enum class TextureId
    {
        None = 0,
        ShadowChecker = 1, // W 的 8×8 棋盘格
        FloorPaper = 2     // 地面纸纹
    };
}
