cmake_minimum_required(VERSION 3.22)
project(PresetFlowDark VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.4)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(PresetFlowDark
    COMPANY_NAME "PresetFlow"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE PrFl
    PLUGIN_CODE PfDk
    FORMATS VST3 Standalone
    PRODUCT_NAME "PresetFlow Dark"
)

target_sources(PresetFlowDark PRIVATE
target_sources(PresetFlowDark PRIVATE
    PRESET-MOTIONS-BY-DR.KRYOVAK/Source/PluginProcessor.cpp
    PRESET-MOTIONS-BY-DR.KRYOVAK/Source/PluginEditor.cpp
)

juce_generate_juce_header(PresetFlowDark)
    PRESET-MOTIONS-BY-DR.KRYOVAK/Source/PluginProcessor.cpp
    PRESET-MOTIONS-BY-DR.KRYOVAK/Source/PluginEditor.cpp
)

target_compile_definitions(PresetFlowDark PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(PresetFlowDark PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_basics
    juce::juce_gui_extra
PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
