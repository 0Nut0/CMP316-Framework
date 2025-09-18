
include(FetchContent)

cmake_minimum_required(VERSION 3.28)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
project(CMP316FRAMEWORK LANGUAGES CXX)

add_executable(CMP316FRAMEWORK 
"Framework/SourceFiles/main.cpp" 
"Framework/SourceFiles/Engine.cpp"  "Framework/HeaderFiles/3DRenderer.h" "Framework/SourceFiles/3DRenderer.cpp")

FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-3.2.22)

FetchContent_MakeAvailable(SDL3)

target_include_directories(CMP316FRAMEWORK PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Framework")
target_compile_features(CMP316FRAMEWORK PRIVATE cxx_std_23)
target_link_libraries(CMP316FRAMEWORK PRIVATE SDL3::SDL3)



