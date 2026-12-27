cmake_minimum_required(VERSION 3.21)
project(GameProject LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(GameProject
    source/main.cpp
    source/Core/GameObject.cpp
    source/Core/InputManager.cpp
    source/Core/StateManager.cpp
    source/Core/Timer.cpp
    source/ECS/ComponentManager.cpp
    source/ECS/EntityManager.cpp
    source/ECS/SystemManager.cpp
    source/Systems/RendererSystem.cpp
)
target_include_directories(GameProject PRIVATE source)
target_compile_options(GameProject PRIVATE
    -Wall $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti -fno-exceptions>)

# vshader.v.pica -> vshader.shbin -> vshader_shbin.h
ctr_add_shader_library(vshader source/Shaders/vshader.v.pica)
dkp_add_embedded_binary_library(shaders vshader)

target_link_libraries(GameProject PRIVATE shaders citro3d)

ctr_generate_smdh(GameProject.smdh NAME "GameProject" DESCRIPTION "3DS game" AUTHOR "Gideon")
ctr_create_3dsx(GameProject SMDH GameProject.smdh)