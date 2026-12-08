add_library(engine STATIC
    Board.cpp
    Board.h
    Timer.cpp
    Timer.h
)

target_include_directories(engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(engine PUBLIC cxx_std_17)
