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

FetchContent_Declare(DirectXTK GIT_REPOSITORY "https://github.com/microsoft/DirectXTK" GIT_TAG "sept2023" )

FetchContent_MakeAvailable(DirectXTK)




add_executable (NuttyEngine 
    "SourceFiles/NuttyEngine.cpp" 
    "HeaderFiles/NuttyEngine.h" 
    "../Game/Game.h" 
    "HeaderFiles/Singleton.h" 
    "SourceFiles/Singleton.cpp" 
    "Graphics/D3D11Renderer.h" 
    "Graphics/D3D11Renderer.cpp" 
    "SourceFiles/main.cpp" 
    "Graphics/ID3D11Renderer.h" 
    "HeaderFiles/IGame.h" 
    "BaseClasses/BaseShader.h" 
    "BaseClasses/BaseShader.cpp" 
    "Graphics/MatrixBuffer.h" 
    "Graphics/ShaderClasses/DefaultShader.h" 
    "Graphics/ShaderClasses/DefaultShader.cpp" 
    "Graphics/ResourceFiles/Default_vs.hlsl" 
    "Graphics/ResourceFiles/Default_ps.hlsl" 
    "Graphics/Vertex.h" 
    "HeaderFiles/DefaultCam.h" 
    "SourceFiles/DefaultCam.cpp" 
    "HeaderFiles/ICamera.h" 
    "Graphics/InstanceData.h"  
    "HeaderFiles/Cube.h" 
    "Graphics/Geometry/Cube.cpp" 
    "BaseClasses/BaseMesh.h" 
    "BaseClasses/BaseMesh.cpp" 
    "Input/Input.cpp"  
    "HeaderFiles/IInput.h" 
    #"SourceFiles/GameObject.cpp" 
    #"HeaderFiles/GameObject.h" 
     
    "Components/TransformComponent.cpp" 
    #"Managers/GameObjectManager.h" 
    #"Managers/GameObjectManager.cpp"
    #"BaseClasses/ObjectPool.h" 
    #"BaseClasses/ObjectPool.cpp" 
    #"HeaderFiles/IGameObject.h" 
    #"Managers/ComponentManager.h" 
    #"Managers/ComponentManager.cpp"
    "Components/TransformComponent.h"
    "Components/TransformComponent.cpp"   
    "ECS/ECS.h" 
    "ECS/ECS.cpp"
    "Libs/entt/entt.hpp"
   "Systems/MeshSytem/MeshSystem.h" 
   "Systems/MeshSytem/MeshSystem.cpp" 
   "HeaderFiles/NuttyIMesher.h" 
   "Components/MeshComponent.h" 
   "Components/CameraComponent.h" 
   "Systems/CameraSystem/CameraSystem.h" 
   "Systems/CameraSystem/CameraSystem.cpp" 
   "HeaderFiles/NuttyICameraSystem.h" 
   "ResourceManager/ResourceManager.h" 
   "ResourceManager/ResourceManager.cpp" 
   "HeaderFiles/INuttyResourceManager.h"
   "Systems/PhysicsSystem/PhysicsSystem.h" 
   "Systems/PhysicsSystem/PhysicsSystem.cpp" 
   "HeaderFiles/INuttyPhysics.h" 
   "Systems/PhysicsSystem/JPHIMPLS/NuttyBodyActivationListener.h" 
   "Systems/PhysicsSystem/JPHIMPLS/NuttyContactListener.h"  
   "Components/RigidBody3D.h"   
   "Systems/PhysicsSystem/JPHIMPLS/BphaseLayer.h" 
   "Systems/PhysicsSystem/JPHIMPLS/Layers.h" 
   "Systems/PhysicsSystem/JPHIMPLS/NuttyContactListener.cpp" 
   "Systems/PhysicsSystem/JPHIMPLS/NuttyBodyActivationListener.cpp" 
   "Components/CollisionComponent.h" 
   "Systems/SceneManager/SceneManager.h" 
   "Systems/SceneManager/SceneManager.cpp" 
   "Systems/SceneManager/Scene.h"
   "Systems/SceneManager/Scene.cpp"
   "HeaderFiles/NuttyISceneManager.h"
 "HeaderFiles/NuttySystem.h" "Systems/TransformSystem/TransformSystem.h" "Systems/TransformSystem/TransformSystem.cpp" "HeaderFiles/NuttyITransformer.h")



# Add source to this project's executable.




target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/HeaderFiles")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/SourceFiles")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Graphics")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/BaseClasses")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Input")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Managers")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Components")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/ECS")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Libs")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Systems")
target_include_directories(NuttyEngine PRIVATE "${CMAKE_SOURCE_DIR}/Game")



#https://stackoverflow.com/questions/71299716/how-to-compile-hlsl-shaders-during-build-with-cmake




set(HLSL_FILES "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/ResourceFiles/Default_vs.hlsl" "${CMAKE_CURRENT_SOURCE_DIR}/Graphics/ResourceFiles/Default_ps.hlsl")


set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/Graphics/ResourceFiles/Default_vs.hlsl" PROPERTIES ShaderType "vs")
set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/Graphics/ResourceFiles/Default_ps.hlsl" PROPERTIES ShaderType "ps")
set_source_files_properties(${HLSL_FILES} PROPERTIES ShaderModel "5_0")

foreach(FILE ${HLSL_FILES})
  get_filename_component(FILE_WE ${FILE} NAME_WE)
  list(APPEND CSO_SHADER_FILES ${CMAKE_BINARY_DIR}/${FILE_WE}.cso)
  get_source_file_property(shadertype ${FILE} ShaderType)
  get_source_file_property(shadermodel ${FILE} ShaderModel)
  add_custom_command(TARGET ${PROJECT_NAME} PRE_LINK
                     COMMAND fxc.exe /nologo /Emain /T${shadertype}_${shadermodel} $<IF:$<CONFIG:DEBUG>,/Od,/O1> /Zi /Fo ${CMAKE_BINARY_DIR}/NuttyEngine/${FILE_WE}.cso /Fd ${CMAKE_BINARY_DIR}/${FILE_WE}.pdb ${FILE}
                     COMMENT "HLSL ${FILE}"
                     WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                     VERBATIM)
endforeach(FILE)




#https://github.com/jrouwe/JoltPhysicsHelloWorld/blob/main/Build/CMakeLists.txt




target_link_libraries(NuttyEngine PRIVATE DirectXTK)
target_link_libraries(NuttyEngine PRIVATE Jolt)
target_link_libraries(NuttyEngine PRIVATE SDL3::SDL3)
target_link_libraries(NuttyEngine PRIVATE d3d11 dxgi d3dcompiler)


if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET NuttyEngine PROPERTY CXX_STANDARD 20)
endif()




# TODO: Add tests and install targets if needed.
