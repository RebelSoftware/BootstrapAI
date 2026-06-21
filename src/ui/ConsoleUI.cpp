#include "ui/ConsoleUI.h"
#include "inference/IInferenceEngine.h"
#include "config/ConfigManager.h"
#include "download/DownloadManager.h"

#include <iostream>
#include <limits>
#include <iomanip>
#include <filesystem>

ConsoleUI::ConsoleUI(std::unique_ptr<IInferenceEngine> engine,
                     ConfigManager& config,
                     DownloadManager& downloader)
    : engine_(std::move(engine))
    , config_(config)
    , downloader_(downloader)
{}

void ConsoleUI::run() {
    std::cout << "\n"
              << "  ╔══════════════════════════════════════╗\n"
              << "  ║       BootstrapAI  v0.1.0             ║\n"
              << "  ║  Your local AI setup assistant        ║\n"
              << "  ╚══════════════════════════════════════╝\n";

    // Load config (silently uses defaults if none exists)
    config_.load();

    bool running = true;
    while (running) {
        showMenu();
        std::cout << "\nEnter choice [1-5]: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: handleDownloadModel(); break;
            case 2: handleListModels();    break;
            case 3: handleConfigure();     break;
            case 4: handleChat();          break;
            case 5: running = false;       break;
            default:
                std::cout << "Invalid choice. Please enter 1-5.\n";
                break;
        }
    }

    engine_->shutdown();
    std::cout << "Goodbye!\n";
}

void ConsoleUI::showMenu() {
    std::cout << "\n─── Main Menu ─────────────────────────────\n"
              << "  1. Download a model\n"
              << "  2. List downloaded models\n"
              << "  3. Configure settings\n"
              << "  4. Chat with model\n"
              << "  5. Exit\n";
}

void ConsoleUI::handleDownloadModel() {
    std::cout << "\n─── Download Model ────────────────────────\n";
    auto models = DownloadManager::recommendedModels();

    std::cout << "Recommended beginner-friendly models:\n";
    for (size_t i = 0; i < models.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << models[i].first
                  << "  (" << models[i].second << ")\n";
    }
    std::cout << "  " << (models.size() + 1) << ". Enter a custom URL\n";

    std::cout << "Choice: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string url;
    if (choice >= 1 && static_cast<size_t>(choice) <= models.size()) {
        // TODO: resolve to actual download URL
        url = models[choice - 1].first;
    } else if (static_cast<size_t>(choice) == models.size() + 1) {
        std::cout << "Enter model URL: ";
        std::getline(std::cin, url);
    } else {
        std::cout << "Invalid choice.\n";
        return;
    }

    auto dest = config_.modelsDir() / "downloaded_model.gguf"; // placeholder name
    std::cout << "Downloading to " << dest << " ...\n";

    bool ok = downloader_.download(url, dest,
        [this](size_t now, size_t total) { showProgress(now, total); });

    if (ok) {
        std::cout << "\nDownload complete!\n";
        config_.setModelPath(dest.string());
        config_.save();
    } else {
        std::cout << "\nDownload failed.\n";
    }
}

void ConsoleUI::handleListModels() {
    std::cout << "\n─── Downloaded Models ─────────────────────\n";
    auto dir = config_.modelsDir();
    if (!std::filesystem::exists(dir)) {
        std::cout << "No models downloaded yet.\n";
        return;
    }

    for (const auto& entry : std::filesystem::directory_iterator(dir)) {
        auto size = std::filesystem::file_size(entry.path());
        auto sizeMb = size / (1024.0 * 1024.0);
        std::cout << "  " << entry.path().filename().string()
                  << "  (" << std::fixed << std::setprecision(1) << sizeMb << " MB)\n";
    }
}

void ConsoleUI::handleConfigure() {
    std::cout << "\n─── Configuration ─────────────────────────\n";
    std::cout << "  Engine:     " << config_.engineName() << "\n";
    std::cout << "  Model:      " << (config_.modelPath().empty()
                                        ? "(none)" : config_.modelPath()) << "\n";
    std::cout << "  Models dir: " << config_.modelsDir().string() << "\n";
    std::cout << "  Mirror:     " << config_.downloadMirror() << "\n";

    std::cout << "\nPress Enter to return to menu.";
    std::cin.get();
}

void ConsoleUI::handleChat() {
    if (config_.modelPath().empty()) {
        std::cout << "No model configured. Please download one first (option 1).\n";
        return;
    }

    if (!engine_->initialize(config_.modelPath())) {
        std::cout << "Failed to initialise the inference engine.\n";
        return;
    }

    std::cout << "\n─── Chat Mode ─────────────────────────────\n"
              << "Type your messages. Type /quit to exit.\n\n";

    std::string input;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);
        if (input == "/quit" || input == "/exit") break;

        auto response = engine_->generate(input);
        if (response) {
            std::cout << *response << "\n\n";
        } else {
            std::cout << "(no response)\n";
        }
    }

    engine_->shutdown();
}

void ConsoleUI::showProgress(size_t now, size_t total) {
    if (total == 0) {
        std::cout << "\r  Downloaded: " << (now / 1024) << " KB    " << std::flush;
        return;
    }
    int pct = static_cast<int>((now * 100) / total);
    std::cout << "\r  Progress: " << pct << "% "
              << (now / (1024 * 1024)) << "/" << (total / (1024 * 1024)) << " MB"
              << std::flush;
}
