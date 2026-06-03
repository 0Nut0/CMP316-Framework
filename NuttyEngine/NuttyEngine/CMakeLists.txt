# CMakeList.txt : CMake project for NuttyEngine, include source and define
# project specific logic here.
#


include(FetchContent)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/NuttyEngine)


FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-3.2.22)

FetchContent_MakeAvailable(SDL3)

# Include Jolt
FetchContent_Declare(JoltPhysics GIT_REPOSITORY "https://github.com/jrouwe/JoltPhysics" GIT_TAG "v5.4.0" SOURCE_SUBDIR "Build")

FetchContent_MakeAvailable(JoltPhysics)

##FetchContent_Declare(DirectXTK GIT_REPOSITORY "https://github.com/microsoft/DirectXTK" GIT_TAG "sept2023" )

##FetchContent_MakeAvailable(DirectXTK)

FetchContent_Declare(ImGui GIT_REPOSITORY "https://github.com/ocornut/imgui" GIT_TAG "v1.92.5")

FetchContent_MakeAvailable(ImGui)

FetchContent_Declare(BGFX GIT_REPOSITORY "https://github.com/bkaradzic/bgfx.cmake-archived")

FetchContent_MakeAvailable(BGFX)

FetchContent_Declare(GLM GIT_REPOSITORY "https://github.com/g-truc/glm" GIT_TAG "1.0.2")

FetchContent_MakeAvailable(GLM)


file(GLOB_RECURSE SRC_FILES ${CMAKE_CURRENT_SOURCE_DIR}/Core/*.cpp)
file(GLOB_RECURSE HDR_FILES ${CMAKE_CURRENT_SOURCE_DIR}/Core/*.h)

file(GLOB_RECURSE VERTEX_SHADERS "${CMAKE_CURRENT_SOURCE_DIR}/Core/Graphics/NuttyRenderer_BGFX/Shaders/ResourceFiles/VertexShaders/*.sc")
file(GLOB_RECURSE FRAGMENT_SHADERS "${CMAKE_CURRENT_SOURCE_DIR}/Core/Graphics/NuttyRenderer_BGFX/Shaders/ResourceFiles/PixelShaders/*.sc")
set(vDefFile "${CMAKE_CURRENT_SOURCE_DIR}/Core/Graphics/NuttyRenderer_BGFX/Shaders/ResourceFiles/Global/vDef.sc")
#compiling shaders
BGFX_COMPILE_SHADERS(
    TYPE VERTEX
    SHADERS VERTEX_SHADERS
    VARYING_DEF vDefFile
    OUTPUT_DIR ${CMAKE_BINARY_DIR}/GeneratedShaders
    AS_HEADERS
)

BGFX_COMPILE_SHADERS(
    TYPE FRAGMENT
    SHADERS FRAGMENT_SHADERS
    VARYING_DEF vDefFile
    OUTPUT_DIR ${CMAKE_BINARY_DIR}/GeneratedShaders
    AS_HEADERS
)


set(SHADER_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/GeneratedShaders")
set(ASSET_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Assets")

file(GLOB_RECURSE GENERATED_SHADERS ${SHADER_DIR})

add_executable (NuttyEngine ${SRC_FILES} ${HDR_FILES} ${GENERATED_SHADERS})

make_directory("${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Assets")
make_directory("${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/GeneratedShaders")

#get the previous directory level
get_filename_component(PARENT_DIR "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)

#runs a cmake command after building the engine to copy the asset directory of the game into the engines runtime asset folder
add_custom_command(TARGET NuttyEngine POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${PARENT_DIR}/Game/Assets" "${ASSET_DIR}" COMMENT "Copying directory "${CMAKE_CURRENT_SOURCE_DIR}/Game/Assets" into "${ASSET_DIR}"")


# Add source to this project's executable.

target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Core")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_SOURCE_DIR}/Game")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_BINARY_DIR}/GeneratedShaders")



#https://stackoverflow.com/questions/71299716/how-to-compile-hlsl-shaders-during-build-with-cmake
#https://github.com/jrouwe/JoltPhysicsHelloWorld/blob/main/Build/CMakeLists.txt

target_link_libraries(NuttyEngine PRIVATE Jolt)
target_link_libraries(NuttyEngine PRIVATE SDL3::SDL3)
target_link_libraries(NuttyEngine PRIVATE bgfx) #might remove
target_link_libraries(NuttyEngine PRIVATE bx)
target_link_libraries(NuttyEngine PRIVATE glslang)
target_link_libraries(NuttyEngine PRIVATE glsl-optimizer)
target_link_libraries(NuttyEngine PRIVATE bimg)
target_link_libraries(NuttyEngine PRIVATE glm)





#set(HLSL_FILES "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/ResourceFiles/Default_vs.hlsl" "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/ResourceFiles/Default_ps.hlsl")


#set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/Graphics/ResourceFiles/Default_vs.hlsl" PROPERTIES ShaderType "vs")
#set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/Graphics/ResourceFiles/Default_ps.hlsl" PROPERTIES ShaderType "ps")
#set_source_files_properties(${HLSL_FILES} PROPERTIES ShaderModel "5_0")

#foreach(FILE ${HLSL_FILES})
 # get_filename_component(FILE_WE ${FILE} NAME_WE)
  #list(APPEND CSO_SHADER_FILES ${CMAKE_BINARY_DIR}/${FILE_WE}.cso)
  #get_source_file_property(shadertype ${FILE} ShaderType)
  #get_source_file_property(shadermodel ${FILE} ShaderModel)
  #add_custom_command(TARGET ${PROJECT_NAME} PRE_LINK
   #                  COMMAND fxc.exe /nologo /Emain /T${shadertype}_${shadermodel} $<IF:$<CONFIG:DEBUG>,/Od,/O1> /Zi /Fo ${CMAKE_BINARY_DIR}/NuttyEngine/${FILE_WE}.cso /Fd ${CMAKE_BINARY_DIR}/${FILE_WE}.pdb ${FILE}
    #                 COMMENT "HLSL ${FILE}"
     #                WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
      #               VERBATIM)
#endforeach(FILE)







##target_link_libraries(NuttyEngine PRIVATE DirectXTK) #Might remove
##target_link_libraries(NuttyEngine PRIVATE d3d11 dxgi d3dcompiler) #might remove


Set(IMGUI_SOURCE_DIR ${CMAKE_BINARY_DIR}/_deps/imgui-src)

# Create a static library for ImGui
add_library(imgui STATIC 
"${IMGUI_SOURCE_DIR}/imgui.cpp"
"${IMGUI_SOURCE_DIR}/imgui_draw.cpp" 
"${IMGUI_SOURCE_DIR}/imgui_widgets.cpp"
"${IMGUI_SOURCE_DIR}/imgui_tables.cpp"
"${IMGUI_SOURCE_DIR}/backends/imgui_impl_dx12.cpp"
)
target_include_directories(imgui PUBLIC ${IMGUI_SOURCE_DIR})

target_link_libraries(NuttyEngine PRIVATE imgui)





##if (CMAKE_VERSION VERSION_GREATER 3.12)
  ##set_property(TARGET NuttyEngine PROPERTY CXX_STANDARD 20)
##endif()




# TODO: Add tests and install targets if needed.
