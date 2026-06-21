#pragma once

/// @brief Top-level application orchestrator.
///
/// Creates the inference engine, configuration manager, download manager,
/// and console UI, then hands control to the UI event loop.
class Application {
public:
    Application() = default;
    ~Application() = default;

    /// @brief Initialise subsystems and start the UI.
    /// @return Exit code (0 on success).
    int run(int argc, char* argv[]);
};
