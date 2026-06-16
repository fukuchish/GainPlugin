cmake_minimum_required(VERSION 3.22)
project(GainPlugin VERSION 0.0.1)

set(JUCE_DIR "C:/JUCE")
add_subdirectory(${JUCE_DIR} JUCE)

juce_add_plugin(GainPlugin
    PLUGIN_MANUFACTURER_CODE Manu
    PLUGIN_CODE Gain
    FORMATS VST3
    PRODUCT_NAME "GainPlugin"
    NEEDS_VST3_RESOURCES TRUE
)

target_sources(GainPlugin PRIVATE
    src/PluginProcessor.cpp
    src/PluginEditor.cpp
)

target_compile_features(GainPlugin PRIVATE cxx_std_17)

target_compile_definitions(GainPlugin PRIVATE
    JUCE_IGNORE_VST3_MISMATCHED_PARAMETER_ID_WARNING=1
)

target_link_libraries(GainPlugin PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
)