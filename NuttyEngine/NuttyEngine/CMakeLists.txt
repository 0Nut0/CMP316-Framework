# CMakeList.txt : CMake project for NuttyEngine, include source and define
# project specific logic here.
#
include(FetchContent)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/NuttyEngine)

FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-3.2.22)

FetchContent_MakeAvailable(SDL3)

# Add source to this project's executable.
add_executable (NuttyEngine "SourceFiles/NuttyEngine.cpp" "HeaderFiles/NuttyEngine.h" "HeaderFiles/Game.h" "HeaderFiles/Singleton.h" "SourceFiles/Singleton.cpp" "HeaderFiles/D3D11Renderer.h" "SourceFiles/D3D11Renderer.cpp" "SourceFiles/main.cpp" "HeaderFiles/ID3D11Renderer.h" "HeaderFiles/IGame.h")


target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/HeaderFiles")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/SourceFiles")

target_link_libraries(NuttyEngine PRIVATE SDL3::SDL3)
target_link_libraries(NuttyEngine PRIVATE d3d11 dxgi d3dcompiler)

target_compile_definitions(NuttyEngine PRIVATE ENGINE_EXPORTS)


if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET NuttyEngine PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
