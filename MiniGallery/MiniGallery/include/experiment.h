#pragma once

#include <string>

#include "camera.h"
#include "config.h"
#include "framebuffer.h"
#include "logger.h"
#include "scene.h"

namespace gallery
{
    // E1 / E2 / E3 的基线与“只改一个条件”的入口；预测与实测记录后续补全。
    class ExperimentManager
    {
    public:
        ExperimentId current = ExperimentId::None;

        void loadBaseline(ExperimentId experiment, Scene& scene, Camera& camera);
        void applySingleChange(ExperimentId experiment, Scene& scene, Camera& camera);
        void captureEvidence(
            ExperimentId experiment,
            const std::string& phase,
            const Framebuffer& framebuffer);
    };
}
