#pragma once

#include <string>
#include <filesystem>

/// @brief Manages application configuration.
///
/// Stores settings such as the active model path, chosen inference engine,
/// download mirror, etc.  Configuration is persisted to a JSON or TOML file
/// in the user's config directory.
class ConfigManager {
public:
    ConfigManager();
    ~ConfigManager() = default;

    /// @brief Load configuration from the default path.
    bool load();

    /// @brief Save the current configuration to disk.
    bool save() const;

    // ── Accessors ──────────────────────────────────────────────────────────
    std::string modelPath() const               { return modelPath_; }
    void setModelPath(const std::string& path)  { modelPath_ = path; }

    std::string engineName() const              { return engineName_; }
    void setEngineName(const std::string& name) { engineName_ = name; }

    std::string downloadMirror() const          { return downloadMirror_; }
    void setDownloadMirror(const std::string& m){ downloadMirror_ = m; }

    /// @brief Path where models are stored locally.
    std::filesystem::path modelsDir() const;

private:
    std::filesystem::path configFilePath() const;

    std::string modelPath_;
    std::string engineName_ = "ligguf";
    std::string downloadMirror_ = "https://huggingface.co";
};
