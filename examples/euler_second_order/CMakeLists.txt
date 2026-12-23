cmake_minimum_required(VERSION 3.16)

project(EulerSolver)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

FetchContent_Declare(
    matplotplusplus
    GIT_REPOSITORY https://github.com/alandefreitas/matplotplusplus.git
    GIT_TAG v1.2.2
)

FetchContent_MakeAvailable(matplotplusplus)

add_executable(EulerSolver
    src/main.cpp
)

target_link_libraries(EulerSolver PRIVATE matplot)