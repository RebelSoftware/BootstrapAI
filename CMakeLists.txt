cmake_minimum_required(VERSION 3.16)
project(BootstrapAI VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ── Options ──────────────────────────────────────────────────────────────────
option(BUILD_TESTS "Build unit tests" ON)

# ── Library sources (all non-main sources) ────────────────────────────────────
set(LIB_SOURCES
    src/app/Application.cpp
    src/inference/LiggufEngine.cpp
    src/ui/ConsoleUI.cpp
    src/config/ConfigManager.cpp
    src/download/DownloadManager.cpp
)

set(LIB_HEADERS
    src/app/Application.h
    src/inference/IInferenceEngine.h
    src/inference/LiggufEngine.h
    src/ui/ConsoleUI.h
    src/config/ConfigManager.h
    src/download/DownloadManager.h
)

# ── Static library ────────────────────────────────────────────────────────────
add_library(${PROJECT_NAME}_lib STATIC ${LIB_SOURCES} ${LIB_HEADERS})

target_include_directories(${PROJECT_NAME}_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/src
)

# libcurl for HTTP downloads
find_package(CURL REQUIRED)
target_link_libraries(${PROJECT_NAME}_lib PUBLIC CURL::libcurl)

# ── Executable ────────────────────────────────────────────────────────────────
add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_lib)

# ── Tests ─────────────────────────────────────────────────────────────────────
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# ── Install ───────────────────────────────────────────────────────────────────
install(TARGETS ${PROJECT_NAME} ${PROJECT_NAME}_lib DESTINATION bin)
