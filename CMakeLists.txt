cmake_minimum_required(VERSION 3.20)

project(PolyPulse VERSION 0.1.0 LANGUAGES C CXX)

# ==============================================================================
# PolyPulse Project - Root Build Configuration
# Tag: #CORE
# ==============================================================================

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")

# ------------------------------------------------------------------------------
# JUCE Configuration (FetchContent)
# ------------------------------------------------------------------------------
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        develop
)
FetchContent_MakeAvailable(JUCE)

# ------------------------------------------------------------------------------
# Source Files
# ------------------------------------------------------------------------------
file(GLOB_RECURSE SourceFiles "Source/*.cpp" "Source/*.h")
file(GLOB_RECURSE SharedFiles "SharedModules/*.cpp" "SharedModules/*.h")

# ------------------------------------------------------------------------------
# Plugin Target
# ------------------------------------------------------------------------------
juce_add_plugin(PolyPulse
    COMPANY_NAME "PolyPulse Audio"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE "Poly"
    PLUGIN_CODE "PLPS"
    FORMATS VST3 Standalone
    PRODUCT_NAME "PolyPulse"
    BUNDLE_ID "com.polypulse.polypulse")

target_sources(PolyPulse PRIVATE
    ${SourceFiles}
    ${SharedFiles})

target_include_directories(PolyPulse PRIVATE
    Source
    Source/Core
    Source/DSP
    Source/UI
    Source/Bridge
    SharedModules)

# ------------------------------------------------------------------------------
# Linking
# ------------------------------------------------------------------------------
target_link_libraries(PolyPulse PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_core
    juce::juce_data_structures
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
    juce::juce_gui_extra
    juce::juce_opengl
    juce::juce_dsp)

# ------------------------------------------------------------------------------
# Compiler Flags
# ------------------------------------------------------------------------------
if(MSVC)
    target_compile_options(PolyPulse PRIVATE /W4)
else()
    target_compile_options(PolyPulse PRIVATE -Wall -Wextra)
    target_compile_definitions(PolyPulse PRIVATE JUCE_VST3_CAN_REPLACE_VST2=0)
endif()

# ------------------------------------------------------------------------------
# Validation Target
# ------------------------------------------------------------------------------
add_custom_target(validate
    COMMAND ${CMAKE_SOURCE_DIR}/Tests/run_validation.sh ${CMAKE_BINARY_DIR}/PolyPulse_artefacts/VST3/PolyPulse.vst3
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Running pluginval verification..."
    DEPENDS PolyPulse_VST3
)
