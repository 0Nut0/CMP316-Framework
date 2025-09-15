
include(FetchContent)

cmake_minimum_required(VERSION 3.28)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
project(CMP316FRAMEWORK LANGUAGES CXX)

add_executable(main "Framework/main.cpp")

FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-3.2.22)

FetchContent_MakeAvailable(SDL3)


target_compile_features(main PRIVATE cxx_std_23)
target_link_libraries(main PRIVATE SDL3::SDL3)

