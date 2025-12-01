set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/NuttyEngine)
set(CMAKE_MAXIMUM_RECURSION_DEPTH 2000)

add_library(Game SHARED 
	"Game.cpp"
	"Scenes/Level/LevelScene.cpp"
	"Scenes/Level/LevelScene.h"
)

#game includes
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/Game")


#engine includes
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/HeaderFiles")
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/Systems")
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/Graphics")
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/ECS")
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/Components")
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/Libs")



#C:\UniWork\cmp316\CMP316-Framework\NuttyEngine\out\build\x64-debug\_deps\sdl3-src\include\SDL3
