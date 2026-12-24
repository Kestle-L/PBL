#include <chrono>
#include <thread>

#include "application.h"

int main(int argc, char* argv[])
{
    if (!gallery::initializeApplication(argc, argv))
        return 1;

    using Clock = std::chrono::steady_clock;
    auto previousTime = Clock::now();

    while (gallery::isApplicationRunning())
    {
        const auto currentTime = Clock::now();
        const float deltaSeconds =
            std::chrono::duration<float>(currentTime - previousTime).count();
        previousTime = currentTime;

        gallery::processInput();
        if (!gallery::isApplicationRunning())
            break;

        gallery::update(deltaSeconds);
        gallery::renderFrame();
        gallery::presentFrame();

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    gallery::shutdownApplication();
    return 0;
}
