cmake_minimum_required(VERSION 3.26)
project(puissance4 C)

set(CMAKE_C_STANDARD 11)

include_directories(/opt/homebrew/include/SDL2)
link_directories(/opt/homebrew/lib)

find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})

add_executable(puissance4 main.c)
target_link_libraries(puissance4 ${SDL2_LIBRARIES})