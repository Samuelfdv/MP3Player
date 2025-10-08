cmake_minimum_required(VERSION 3.16)
project(MP3Player)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

set(CMAKE_AUTOMOC ON)

add_executable(mp3player src/mp3player_simple_audio.cpp)

target_link_libraries(mp3player Qt6::Core Qt6::Widgets)

if(WIN32)
    target_link_libraries(mp3player winmm)
endif()
