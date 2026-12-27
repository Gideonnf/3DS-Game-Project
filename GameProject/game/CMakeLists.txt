add_executable(GameProject source/main.cpp)
target_include_directories(GameProject PRIVATE source)
target_link_libraries(GameProject PRIVATE engine)

if(NINTENDO_3DS)
    target_sources(GameProject PRIVATE 3ds/TriangleView.cpp)
    ctr_generate_smdh(GameProject.smdh
        NAME "GameProject" DESCRIPTION "3DS game" AUTHOR "Gideon")
    ctr_create_3dsx(GameProject SMDH GameProject.smdh)
else()
    target_sources(GameProject PRIVATE pc/TriangleView.cpp)
endif()