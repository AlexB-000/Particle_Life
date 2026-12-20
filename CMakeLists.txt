cmake_minimum_required(VERSION 3.28)
project(Particle_Life LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

find_package(OpenMP)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/fonts
    DESTINATION ${CMAKE_BINARY_DIR}/bin)

add_executable(particlelife)
target_sources(particlelife
PRIVATE
    src/main.cpp
    src/events.cpp
    src/utils.cpp
    src/quadTree.cpp
)
target_compile_features(particlelife PRIVATE cxx_std_17)
target_link_libraries(particlelife PRIVATE SFML::Graphics OpenMP::OpenMP_CXX)
target_compile_options(particlelife PRIVATE -O3)
