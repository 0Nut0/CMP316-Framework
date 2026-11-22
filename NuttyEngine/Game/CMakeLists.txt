set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
file(GLOB_RECURSE SRC_FILES CMAKE_CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/Game/*.cpp)
file(GLOB_RECURSE HDR_FILES CMAKE_CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/Game/*.h)


add_library(Game SHARED ${SRC_FILES} ${HDR_FILES})
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/Game")
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/Core")
target_link_libraries(Game PRIVATE glm-header-only)
target_link_libraries(Game PRIVATE Jolt)
target_link_libraries(Game PRIVATE NuttyCore)

target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/Core/Systems/GameObjectManager/Gameobject.h")





