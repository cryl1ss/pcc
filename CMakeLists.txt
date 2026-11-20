cmake_minimum_required(VERSION 4.4)
project(pcc_semestralka)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(pcc_semestralka
        main.cpp
        entity.cpp
        lane.cpp
        terminal.cpp
        game_engine.cpp
)

target_link_libraries(pcc_semestralka PRIVATE Threads::Threads)
