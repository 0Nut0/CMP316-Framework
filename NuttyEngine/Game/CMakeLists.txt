set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/NuttyEngine)
set(CMAKE_MAXIMUM_RECURSION_DEPTH 2000)

add_library(Game SHARED 
	"Game.cpp"
	"Scenes/Level/LevelScene.cpp"
	"Scenes/Level/LevelScene.h"
)
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/Game")
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/Core")




