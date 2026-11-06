# ==============================================================================
#  DAUIGI ENGINE TARGET
#  Layout:  include/dauigi/...  public headers (what games include)
#           src/CMakeLists.txt  the list of source files to compile
#  This file only creates the target and describes how it is used; the source
#  files are attached to it from src/CMakeLists.txt.
# ==============================================================================

# Version header, generated into the build tree.
configure_file(
    ${CMAKE_CURRENT_LIST_DIR}/version.hpp.in
    ${PROJECT_BINARY_DIR}/generated/dauigi/version.hpp
    @ONLY
)

# STATIC is explicit so a consumer's BUILD_SHARED_LIBS can't change what we build.
# Created without sources on purpose; src/CMakeLists.txt adds them.
add_library(DauigiEngine STATIC)
add_library(Dauigi::Engine ALIAS DauigiEngine)

target_include_directories(DauigiEngine
    PUBLIC
        # $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
        ${PROJECT_SOURCE_DIR}/src
)

# Requires C++20 from the engine and from everything that links it.
target_compile_features(DauigiEngine PUBLIC cxx_std_20)

# PUBLIC while games include SDL headers directly (and map.hpp exposes json).
# Once game code stops touching SDL, the SDL entries can become PRIVATE.
target_link_libraries(DauigiEngine
    PUBLIC
        SDL3::SDL3-shared
        SDL3_ttf::SDL3_ttf-shared
        SDL3_image::SDL3_image-shared
        SDL3_mixer::SDL3_mixer-shared
        nlohmann_json::nlohmann_json
)

message(STATUS "DauigiEngine ${DauigiEngine_VERSION}${DAUIGI_VERSION_SUFFIX}")