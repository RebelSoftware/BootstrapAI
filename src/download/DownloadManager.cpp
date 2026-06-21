#include "download/DownloadManager.h"

#include <iostream>
#include <fstream>
#include <curl/curl.h>

DownloadManager::DownloadManager() = default;

size_t DownloadManager::writeCallback(void* ptr, size_t size, size_t nmemb, void* stream) {
    auto* os = static_cast<std::ofstream*>(stream);
    os->write(static_cast<const char*>(ptr), static_cast<std::streamsize>(size * nmemb));
    return size * nmemb;
}

int DownloadManager::progressCallback(void* clientp,
                                       curl_off_t dltotal, curl_off_t dlnow,
                                       curl_off_t /* ultotal */, curl_off_t /* ulnow */) {
    auto* cb = static_cast<ProgressCallback*>(clientp);
    if (cb && *cb) {
        (*cb)(static_cast<size_t>(dlnow), static_cast<size_t>(dltotal));
    }
    return 0;
}

bool DownloadManager::download(const std::string& url,
                                const std::filesystem::path& dest,
                                ProgressCallback onProgress) {
    cancelled_ = false;
    std::filesystem::create_directories(dest.parent_path());

    std::ofstream file(dest, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "[download] Failed to open output file: " << dest << "\n";
        return false;
    }

    CURL* curl = curl_easy_init();
    if (!curl) {
        std::cerr << "[download] Failed to initialise libcurl\n";
        return false;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &file);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_XFERINFOFUNCTION, progressCallback);
    curl_easy_setopt(curl, CURLOPT_XFERINFODATA, &onProgress);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    file.close();

    if (res != CURLE_OK) {
        std::cerr << "[download] curl error: " << curl_easy_strerror(res) << "\n";
        if (!cancelled_) {
            std::filesystem::remove(dest);
        }
        return false;
    }

    return true;
}

void DownloadManager::cancel() {
    cancelled_ = true;
}

std::vector<std::pair<std::string, std::string>> DownloadManager::recommendedModels() {
    return {
        {"TinyLlama/TinyLlama-1.1B-Chat-v1.0",   "GGUF format, ~700 MB, good for CPU"},
        {"Qwen/Qwen2-0.5B-Instruct-GGUF",         "Very small, ~350 MB, fast on CPU"},
        {"microsoft/Phi-3-mini-4k-instruct-gguf", "~2 GB, better quality, still CPU-friendly"},
    };
}
