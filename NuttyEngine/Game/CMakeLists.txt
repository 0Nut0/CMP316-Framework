set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/NuttyEngine)

file(GLOB_RECURSE SRC_FILES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
file(GLOB_RECURSE HDR_FILES ${CMAKE_CURRENT_SOURCE_DIR}/*.h)

add_library(Game SHARED ${SRC_FILES} ${HDR_FILES})
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/Game")
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/NuttyEngine/Core")
target_link_libraries(Game PRIVATE glm-header-only)
target_link_libraries(Game PRIVATE Jolt)





