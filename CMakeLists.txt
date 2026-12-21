cmake_minimum_required(VERSION 3.28)
project(Particle_Life LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(BUILD_BASIC "Build basic world with walls version" ON)
option(BUILD_CYCLIC "Build cyclic world version" ON)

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

if (BUILD_BASIC)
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
endif()
if (BUILD_CYCLIC)
    add_executable(particlelife_cyclic)
    target_sources(particlelife_cyclic
    PRIVATE
        src/main.cpp
        src/events.cpp
        src/utils.cpp
        src/quadTree.cpp
    )
    target_compile_features(particlelife_cyclic PRIVATE cxx_std_17)
    target_link_libraries(particlelife_cyclic PRIVATE SFML::Graphics OpenMP::OpenMP_CXX)
    target_compile_options(particlelife_cyclic PRIVATE -O3)
    target_compile_definitions(particlelife_cyclic PRIVATE CYCLIC)
endif()