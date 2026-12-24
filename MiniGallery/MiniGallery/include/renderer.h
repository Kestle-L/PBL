#pragma once

#include "camera.h"
#include "config.h"
#include "framebuffer.h"
#include "scene.h"
#include "shadow.h"

namespace gallery
{
    // CPU 管线：模型/视点/投影变换、裁剪、背面剔除、光栅化、深度、纹理、光照。
    // 只声明接口，具体实现后续填入。
    class Renderer
    {
    public:
        Framebuffer framebuffer;
        ShadowMap shadowMap;

        ShadingMode shadingMode = ShadingMode::Phong;
        bool shadowsEnabled = true;
        bool showLightDepthMap = false;

        void resizeFramebuffer(int width, int height);
        void renderScene(const Scene& scene, const Camera& camera);
        void renderLightDepthMap(const Scene& scene, const Camera& camera);
    };
}
