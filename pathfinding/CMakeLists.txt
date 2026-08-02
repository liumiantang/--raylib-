cmake_minimum_required(VERSION 3.12)
project(pathfinding)

add_executable(game 
    main.c
    map.c
    dfs.c
    astar.c
    visualizer.c
    danger_field.c
)

find_package(raylib REQUIRED)
target_link_libraries(game PRIVATE raylib)
