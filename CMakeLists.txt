
cmake_minimum_required(VERSION 3.15)

set(PROJECT_NAME JuceWIndowsTypefaces)

project(${PROJECT_NAME} VERSION 0.1 LANGUAGES CXX )
set(CMAKE_CXX_STANDARD 17)

set(JUCE_PATH CACHE STRING "Path to JUCE")
message("JUCE path: ${JUCE_PATH}")


message("project name : ${PROJECT_NAME}")

set(CMAKE_XCODE_GENERATE_SCHEME ON)
set(CMAKE_OSX_ARCHITECTURES "arm64")
set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum OS X deployment version" FORCE)

add_subdirectory(${JUCE_PATH} juce)

set_property(GLOBAL PROPERTY JUCE_COPY_PLUGIN_AFTER_BUILD ON)

if (APPLE)
    # Target OS versions down to 10.11
    set (CMAKE_OSX_DEPLOYMENT_TARGET "10.11" CACHE INTERNAL "")
endif()

set_property(GLOBAL PROPERTY USE_FOLDERS YES)
option(JUCE_ENABLE_MODULE_SOURCE_GROUPS "Enable Module Source Groups" ON)

message("copy plugins: " ${JUCE_COPY_PLUGIN_AFTER_BUILD})
message("project name : ${PROJECT_NAME}" )
juce_add_plugin(${PROJECT_NAME}
        PLUGIN_MANUFACTURER_CODE Juce               # A four-character manufacturer id with at least one upper-case character
        PLUGIN_CODE Dem0                            # A unique four-character plugin id with exactly one upper-case character
        # GarageBand 10.3 requires the first letter to be upper-case, and the remaining letters to be lower-case
        FORMATS VST3 Standalone                  # The formats to build. Other valid formats are: AAX Unity VST AU AUv3
        PRODUCT_NAME "JuceWIndowsTypefaces"       # The name of the final executable, which can differ from the target name
)
set_target_properties(${PROJECT_NAME} PROPERTIES
        JUCE_COPY_PLUGIN_AFTER_BUILD ${JUCE_COPY_PLUGIN_AFTER_BUILD})


set_target_properties(${PROJECT_NAME}  PROPERTIES
    C_VISIBILITY_PRESET hidden
    CXX_VISIBILITY_PRESET hidden
)

set(SourceFiles
    src/PluginProcessor.h
    src/PluginProcessor.cpp
    src/PluginEditor.h
    src/PluginEditor.cpp
)

target_sources(${PROJECT_NAME} PRIVATE ${SourceFiles})

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src PREFIX src FILES ${SourceFiles})


target_compile_definitions(${PROJECT_NAME} PRIVATE
        JUCE_WEB_BROWSER=0  # If you remove this, add `NEEDS_WEB_BROWSER TRUE` to the `juce_add_plugin` call
        JUCE_USE_CURL=0     # If you remove this, add `NEEDS_CURL TRUE` to the `juce_add_plugin` call
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(${PROJECT_NAME} PRIVATE
        juce::juce_audio_devices
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_gui_basics
        juce::juce_gui_extra
        juce::juce_recommended_warning_flags
)


juce_add_binary_data(BinaryData SOURCES
    Inter/static/Inter_18pt-Regular.ttf
)

target_link_libraries(${PROJECT_NAME} PRIVATE BinaryData)
