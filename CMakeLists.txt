cmake_minimum_required(VERSION 3.19)
project(Minesweeper LANGUAGES CXX)

set(MINESWEEPER_ICONS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/resource")

add_subdirectory(engine)
add_subdirectory(QtMine)
