set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/NuttyEngine)


add_library(Game SHARED "Game.cpp")

target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/HeaderFiles")
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/Graphics")

#C:\UniWork\cmp316\CMP316-Framework\NuttyEngine\out\build\x64-debug\_deps\sdl3-src\include\SDL3
