set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/NuttyEngine)

add_library(Game SHARED 
	"Game.cpp"
	"Scenes/Level/LevelScene.cpp"
	"Scenes/Level/LevelScene.h"
 "Scenes/Level/CollisionHandler/GameCollisionHandler.h" "Scenes/Level/CollisionHandler/GameCollisionHandler.cpp" )
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/Game")
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/Core")
target_link_libraries(Game PRIVATE glm-header-only)
target_link_libraries(Game PRIVATE Jolt)





