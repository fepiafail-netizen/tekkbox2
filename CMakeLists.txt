cmake_minimum_required(VERSION 3.22)
project(TekkBox VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(TekkBox
    COMPANY_NAME "Tekk Box"
    PRODUCT_NAME "Tekk Box"
    BUNDLE_ID com.tekkbox.tekkbox
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Tekb
    PLUGIN_CODE Tkbx
    VST3_CATEGORIES Instrument Drum
    FORMATS VST3 Standalone)

# Quelldateien im Ordner Source oder direkt im Hauptordner finden
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Source/PluginProcessor.cpp")
    set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Source")
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/PluginProcessor.cpp")
    set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
else()
    message(FATAL_ERROR "PluginProcessor.cpp fehlt. Bitte die 6 Dateien aus dem Ordner Source hochladen.")
endif()
message(STATUS "Quelldateien in: ${SRC_DIR}")

target_sources(TekkBox PRIVATE
    ${SRC_DIR}/PluginProcessor.cpp
    ${SRC_DIR}/PluginEditor.cpp)
target_include_directories(TekkBox PRIVATE ${SRC_DIR})

target_compile_definitions(TekkBox PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(TekkBox
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
