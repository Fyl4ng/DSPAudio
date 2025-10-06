cmake_minimum_required(VERSION 3.22)
project(dspaudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

#RtAudio dependency 
FetchContent_Declare(
    rtaudio
    GIT_REPOSITORY https://github.com/thestk/rtaudio.git
    GIT_TAG 6.0.1
)
FetchContent_MakeAvailable(rtaudio)

#Source files
set(SRC_FILES
    src/main.cpp

    src/audio/AudioDevice.cpp
    src/audio/DSPGraph.cpp

    src/dsp/SineOscillator.cpp
    src/dsp/Gain.cpp
)

#Include directories
include_directories(
    src/audio/include
    src/dsp/include
    src/utils
)

#Executable
add_executable(dspaudio ${SRC_FILES})

#Link dependencies
target_link_libraries(dspaudio PRIVATE rtaudio)
