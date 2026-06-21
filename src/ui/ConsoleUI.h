#pragma once

#include <memory>
#include <string>

class IInferenceEngine;
class ConfigManager;
class DownloadManager;

/// @brief Simple console-based user interface.
///
/// Presents a menu-driven interface for novice users to:
///   - Download and manage models
///   - Configure the inference engine
///   - Chat with the active model
class ConsoleUI {
public:
    ConsoleUI(std::unique_ptr<IInferenceEngine> engine,
              ConfigManager& config,
              DownloadManager& downloader);
    ~ConsoleUI() = default;

    /// @brief Run the main event loop.
    void run();

private:
    void showMenu();
    void handleDownloadModel();
    void handleListModels();
    void handleConfigure();
    void handleChat();
    void showProgress(size_t now, size_t total);

    std::unique_ptr<IInferenceEngine> engine_;
    ConfigManager& config_;
    DownloadManager& downloader_;
};
