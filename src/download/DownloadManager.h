#pragma once

#include <string>
#include <functional>
#include <filesystem>
#include <curl/curl.h>

/// @brief Handles downloading model files from remote sources.
///
/// Uses libcurl for HTTP(S) downloads with progress reporting so the UI
/// can show download status to the user.
class DownloadManager {
public:
    DownloadManager();
    ~DownloadManager() = default;

    /// @brief Progress callback signature: (downloadedBytes, totalBytes) -> void.
    using ProgressCallback = std::function<void(size_t, size_t)>;

    /// @brief Download a model from a URL to a local path.
    /// @param url       Remote URL of the model file.
    /// @param dest      Local destination path.
    /// @param onProgress Optional progress callback.
    /// @return true if the download succeeded.
    bool download(const std::string& url,
                  const std::filesystem::path& dest,
                  ProgressCallback onProgress = nullptr);

    /// @brief Cancel any in-progress download.
    void cancel();

    /// @brief List of recommended small CPU models for beginners.
    static std::vector<std::pair<std::string, std::string>> recommendedModels();

private:
    static size_t writeCallback(void* ptr, size_t size, size_t nmemb, void* stream);
    static int progressCallback(void* clientp,
                                curl_off_t dltotal, curl_off_t dlnow,
                                curl_off_t ultotal, curl_off_t ulnow);

    bool cancelled_ = false;
};
