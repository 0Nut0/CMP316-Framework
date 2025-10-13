# CMakeList.txt : CMake project for NuttyEngine, include source and define
# project specific logic here.
#
include(FetchContent)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/NuttyEngine)

FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-3.2.22)

FetchContent_MakeAvailable(SDL3)

# Add source to this project's executable.
add_executable (NuttyEngine "SourceFiles/NuttyEngine.cpp" "HeaderFiles/NuttyEngine.h" "HeaderFiles/Game.h" "HeaderFiles/Singleton.h" "SourceFiles/Singleton.cpp" "Graphics/D3D11Renderer.h" "Graphics/D3D11Renderer.cpp" "SourceFiles/main.cpp" "Graphics/ID3D11Renderer.h" "HeaderFiles/IGame.h" "BaseClasses/BaseShader.h" "Graphics/MatrixBuffer.h" "Graphics/ShaderClasses/DefaultShader.h" "Graphics/ShaderClasses/DefaultShader.cpp" "Graphics/ResourceFiles/vs.hlsl" "Graphics/ResourceFiles/ps.hlsl")



target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/HeaderFiles")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/SourceFiles")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Graphics")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/BaseClasses")


#https://stackoverflow.com/questions/71299716/how-to-compile-hlsl-shaders-during-build-with-cmake











target_link_libraries(NuttyEngine PRIVATE SDL3::SDL3)
target_link_libraries(NuttyEngine PRIVATE d3d11 dxgi d3dcompiler)

target_compile_definitions(NuttyEngine PRIVATE ENGINE_EXPORTS)


if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET NuttyEngine PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
