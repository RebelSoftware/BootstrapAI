#pragma once

#include <string>
#include <vector>
#include <optional>
#include <functional>

/// @brief Abstract interface for inference engines.
///
/// All inference backends (ligguf, future replacements) must implement this
/// interface so the rest of the application is decoupled from any specific
/// engine.  To add a new engine, implement this interface and register it
/// in the engine factory.
class IInferenceEngine {
public:
    virtual ~IInferenceEngine() = default;

    /// @brief Initialise the engine (load model, allocate resources, etc.).
    /// @param modelPath  Path to the model file on disk.
    /// @return true on success, false on failure.
    virtual bool initialize(const std::string& modelPath) = 0;

    /// @brief Generate a response for the given prompt.
    /// @param prompt  Input text from the user.
    /// @return The generated text, or std::nullopt on error.
    virtual std::optional<std::string> generate(const std::string& prompt) = 0;

    /// @brief Stream-generated tokens through a callback.
    /// @param prompt   Input text from the user.
    /// @param onToken  Callback invoked for each token fragment.
    /// @return true if generation completed normally, false on error.
    virtual bool generateStream(
        const std::string& prompt,
        std::function<void(const std::string&)> onToken) = 0;

    /// @brief Release engine resources.
    virtual void shutdown() = 0;

    /// @brief Human-readable name of this engine (e.g. "ligguf").
    virtual std::string name() const = 0;

    /// @brief Whether the engine requires a GPU.
    virtual bool requiresGpu() const { return false; }

    /// @brief Estimate minimum RAM (in MB) needed to run this engine.
    virtual size_t minimumMemoryMb() const = 0;
};
