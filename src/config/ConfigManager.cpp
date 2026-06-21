#include "config/ConfigManager.h"

#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>   // using nlohmann/json for lightweight JSON parsing

using json = nlohmann::json;

ConfigManager::ConfigManager() = default;

std::filesystem::path ConfigManager::configFilePath() const {
    const char* home = std::getenv("HOME");
    if (!home) home = ".";
    return std::filesystem::path(home) / ".config" / "bootstrapai" / "config.json";
}

std::filesystem::path ConfigManager::modelsDir() const {
    const char* home = std::getenv("HOME");
    if (!home) home = ".";
    return std::filesystem::path(home) / ".local" / "share" / "bootstrapai" / "models";
}

bool ConfigManager::load() {
    auto path = configFilePath();
    std::ifstream file(path);
    if (!file.is_open()) {
        // No config yet — use defaults
        return false;
    }

    try {
        json j;
        file >> j;

        if (j.contains("model_path"))   modelPath_ = j["model_path"];
        if (j.contains("engine"))       engineName_ = j["engine"];
        if (j.contains("download_mirror")) downloadMirror_ = j["download_mirror"];
    } catch (const std::exception& e) {
        std::cerr << "[config] Failed to parse config: " << e.what() << "\n";
        return false;
    }

    return true;
}

bool ConfigManager::save() const {
    auto path = configFilePath();
    std::filesystem::create_directories(path.parent_path());

    json j;
    j["model_path"]       = modelPath_;
    j["engine"]           = engineName_;
    j["download_mirror"]  = downloadMirror_;

    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "[config] Failed to write config to " << path << "\n";
        return false;
    }

    file << j.dump(2) << "\n";
    return true;
}
