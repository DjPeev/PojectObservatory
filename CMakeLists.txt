cmake_minimum_required(VERSION 3.16)
project(observatory CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(observatory
    main.cpp
    Utils.cpp
    CelestialBody.cpp
    Telescope.cpp
    ObservationSession.cpp
    Observatory.cpp
)
