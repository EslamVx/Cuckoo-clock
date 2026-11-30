cmake_minimum_required(VERSION 3.16)
project(CuckooClock VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SFML 3 REQUIRED COMPONENTS Audio Graphics Window System)

add_executable(cuckoo_clock
    src/audio_effects.cpp
    src/main.cpp
    src/clock_hand.cpp
    src/cuckoo_clock.cpp
    src/sfml_clock_renderer.cpp
)
target_include_directories(cuckoo_clock PRIVATE include)
target_link_libraries(cuckoo_clock PRIVATE SFML::Audio SFML::Graphics SFML::Window SFML::System)

if(MSVC)
    target_compile_options(cuckoo_clock PRIVATE /W4 /permissive-)
else()
    target_compile_options(cuckoo_clock PRIVATE -Wall -Wextra -Wpedantic)
endif()
