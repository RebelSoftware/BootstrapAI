#include <gtest/gtest.h>

#include "inference/LiggufEngine.h"
#include "config/ConfigManager.h"

// ── LiggufEngine Tests ───────────────────────────────────────────────────────

TEST(LiggufEngineTest, InitialiseAndShutdown) {
    LiggufEngine engine;
    EXPECT_TRUE(engine.initialize("/fake/model.bin"));
    EXPECT_EQ(engine.name(), "ligguf");
    EXPECT_FALSE(engine.requiresGpu());
    EXPECT_EQ(engine.minimumMemoryMb(), 512);
    engine.shutdown();
}

TEST(LiggufEngineTest, GenerateFailsBeforeInit) {
    LiggufEngine engine;
    auto result = engine.generate("hello");
    EXPECT_FALSE(result.has_value());
}

TEST(LiggufEngineTest, GenerateReturnsAfterInit) {
    LiggufEngine engine;
    engine.initialize("/fake/model.bin");
    auto result = engine.generate("test prompt");
    ASSERT_TRUE(result.has_value());
    EXPECT_TRUE(result->find("test prompt") != std::string::npos);
    engine.shutdown();
}

// ── ConfigManager Tests ──────────────────────────────────────────────────────

TEST(ConfigManagerTest, DefaultValues) {
    ConfigManager cfg;
    EXPECT_EQ(cfg.engineName(), "ligguf");
    EXPECT_TRUE(cfg.modelPath().empty());
    EXPECT_EQ(cfg.downloadMirror(), "https://huggingface.co");
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
