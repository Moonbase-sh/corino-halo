cmake_minimum_required(VERSION 3.22)

project(HALO VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS deployment target")

# Statically link the MSVC runtime so the produced .exe doesn't depend on
# vc_redist installation on the user's machine. Must be set before any
# targets are added (including JUCE via FetchContent), so it lives up here.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Help the Moonbase SDK's find_package calls on macOS / Homebrew.
if(APPLE AND NOT DEFINED OPENSSL_ROOT_DIR)
    execute_process(
        COMMAND brew --prefix openssl@3
        OUTPUT_VARIABLE OPENSSL_ROOT_DIR
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET)
endif()

# Statically link OpenSSL so the .app stays self-contained — the system
# libcurl macOS already ships with provides TLS via SecureTransport, but the
# Moonbase SDK pulls in OpenSSL for JWT verification. Without static linking
# the binary would have a hard dependency on the Homebrew dylib path.
set(OPENSSL_USE_STATIC_LIBS TRUE)

include(FetchContent)

FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.4
    GIT_SHALLOW    TRUE)

set(MOONBASE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(MOONBASE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(MOONBASE_BUILD_JUCE_EXAMPLE OFF CACHE BOOL "" FORCE)
FetchContent_Declare(moonbase_cpp
    GIT_REPOSITORY https://github.com/moonbase-sh/moonbase-cpp.git
    GIT_TAG        v3.0.0
    GIT_SHALLOW    TRUE)

FetchContent_MakeAvailable(JUCE moonbase_cpp)

juce_add_gui_app(HALO
    PRODUCT_NAME             "HALO"
    COMPANY_NAME             "Corino"
    COMPANY_COPYRIGHT        "Corino"
    BUNDLE_ID                "sh.corino.halo"
    VERSION                  "${PROJECT_VERSION}"
    NEEDS_CURL               FALSE)

juce_add_binary_data(HaloAssets SOURCES
    resources/fonts/SpaceGrotesk-Variable.ttf
    resources/fonts/Inter-Variable.ttf
    resources/fonts/JetBrainsMono-Regular.ttf)

target_sources(HALO PRIVATE
    src/Main.cpp
    src/HaloApplication.cpp
    src/MainComponent.cpp
    src/HaloLookAndFeel.cpp
    src/ActivationScreen.cpp
    src/PluginScreen.cpp
    src/LicenseDetailsScreen.cpp
    src/license/HaloLicenseBridge.cpp
    src/ui/HaloKnob.cpp
    src/ui/TransferCurve.cpp
    src/ui/StageToggle.cpp
    src/ui/MiniMeter.cpp
    src/ui/PresetSelector.cpp)

target_include_directories(HALO PRIVATE
    ${CMAKE_SOURCE_DIR}/src)

target_compile_definitions(HALO PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    JUCE_REPORT_APP_USAGE=0
    JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:HALO,JUCE_PRODUCT_NAME>"
    JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:HALO,JUCE_VERSION>"
    # Standalone GUI app: skip the juce_audio_processors path in the bridge
    # so we don't have to drag in PluginHostType / wrapper symbols.
    MOONBASE_JUCE_HAS_AUDIO_PROCESSORS=0)

target_link_libraries(HALO PRIVATE
    HaloAssets
    moonbase::licensing
    juce::juce_gui_basics
    juce::juce_product_unlocking
    juce::juce_cryptography
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
    juce::juce_recommended_lto_flags)

# Static OpenSSL on Windows references a handful of Win32 system libraries
# that vcpkg's OpenSSL config sometimes doesn't propagate. Link them
# explicitly so the .exe builds out of the box.
if(WIN32)
    target_link_libraries(HALO PRIVATE Crypt32 Ws2_32 Bcrypt)
endif()
