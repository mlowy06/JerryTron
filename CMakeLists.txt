cmake_minimum_required(VERSION 3.22)

# ---- Change these to rename the plugin -------------------------------------
set(PLUGIN_NAME  "JerryTron"        CACHE STRING "Name shown in GarageBand / your DAW")
set(PLUGIN_MAKER "PersonalPlugins"    CACHE STRING "Maker name shown in the Audio Units menu")
# -----------------------------------------------------------------------------

if(NOT DEFINED PLUGIN_VERSION)
    set(PLUGIN_VERSION 0.2.0)
endif()
option(COPY_AFTER_BUILD "Install the plugin into your plug-in folders after building" ON)

project(JerryTron VERSION ${PLUGIN_VERSION})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "")
# Builds for both Apple Silicon and Intel Macs
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "")

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.15
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(JerryTron
    COMPANY_NAME "${PLUGIN_MAKER}"
    BUNDLE_ID "com.personalplugins.jerrytron"
    PLUGIN_MANUFACTURER_CODE Pplg
    PLUGIN_CODE Jrtn
    PRODUCT_NAME "${PLUGIN_NAME}"
    FORMATS AU VST3
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    AU_MAIN_TYPE kAudioUnitType_Effect
    COPY_PLUGIN_AFTER_BUILD ${COPY_AFTER_BUILD})

target_sources(JerryTron PRIVATE Source/PluginProcessor.cpp)

target_compile_definitions(JerryTron PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(JerryTron
    PRIVATE juce::juce_audio_utils
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)
