#pragma once

#include "inference/IInferenceEngine.h"

/// @brief Lightweight CPU-only inference engine (ligguf).
///
/// ligguf is designed to be small, portable, and easy to set up — ideal for
/// novice users.  It runs entirely on CPU with minimal dependencies.
class LiggufEngine : public IInferenceEngine {
public:
    LiggufEngine();
    ~LiggufEngine() override;

    // IInferenceEngine interface
    bool initialize(const std::string& modelPath) override;
    std::optional<std::string> generate(const std::string& prompt) override;
    bool generateStream(
        const std::string& prompt,
        std::function<void(const std::string&)> onToken) override;
    void shutdown() override;
    std::string name() const override { return "ligguf"; }
    size_t minimumMemoryMb() const override { return 512; }

private:
    bool initialized_ = false;
    std::string modelPath_;
    // Future: internal inference state, context, etc.
};
