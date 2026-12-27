# Shared code: no 3DS or PC headers in here
add_library(engine STATIC
    source/Core/GameObject.cpp
    source/Core/InputManager.cpp
    source/Core/StateManager.cpp
    source/Core/Timer.cpp
    source/ECS/ComponentManager.cpp
    source/ECS/EntityManager.cpp
    source/ECS/SystemManager.cpp
)
target_include_directories(engine PUBLIC source)

# Same language rules on both platforms
if(MSVC)
    target_compile_options(engine PUBLIC /W3 /GR-)
else()
    target_compile_options(engine PUBLIC
        -Wall $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti -fno-exceptions>)
endif()

if(NINTENDO_3DS)
    # vshader.v.pica -> vshader.shbin -> vshader_shbin.h
    ctr_add_shader_library(vshader platform/3ds/vshader.v.pica)
    dkp_add_embedded_binary_library(shaders vshader)

    target_sources(engine PRIVATE
        platform/3ds/Platform.cpp
        platform/3ds/RendererSystem.cpp
    )
    target_include_directories(engine PUBLIC platform/3ds)
    target_link_libraries(engine PRIVATE shaders PUBLIC citro3d)
else()
    include(FetchContent)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.5.1
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(glfw)
    find_package(OpenGL REQUIRED)

    target_sources(engine PRIVATE platform/pc/Platform.cpp)
    target_link_libraries(engine PRIVATE glfw OpenGL::GL)

    # The ECS check runs on the PC, where it is quick
    add_executable(ecs_test tests/ECSTest.cpp)
    target_link_libraries(ecs_test PRIVATE engine)
endif()