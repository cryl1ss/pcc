cmake_minimum_required(VERSION 3.16)
project(crossy_road)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(crossy_road
        main.cpp
        entity.cpp
        lane.cpp
        terminal.cpp
        game_engine.cpp
        arg_parser.cpp
)

target_link_libraries(crossy_road PRIVATE Threads::Threads)
