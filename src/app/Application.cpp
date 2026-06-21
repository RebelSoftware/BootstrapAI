#include "app/Application.h"
#include "inference/LiggufEngine.h"
#include "config/ConfigManager.h"
#include "download/DownloadManager.h"
#include "ui/ConsoleUI.h"

#include <memory>

int Application::run(int /*argc*/, char* /*argv*/[]) {
    // Create the inference engine (can be swapped by config later)
    auto engine = std::make_unique<LiggufEngine>();

    ConfigManager config;
    DownloadManager downloader;

    ConsoleUI ui(std::move(engine), config, downloader);
    ui.run();

    return 0;
}
