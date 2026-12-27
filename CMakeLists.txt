cmake_minimum_required(VERSION 3.21)

project(ConvexHullAlgorithms LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# Main application
add_executable(ConvexHullAlgorithms
    src/main.cpp
    ${COMMON_SOURCES}
 "src/algorithms/jarvis_march_angle.cpp" "src/geometry/points.cpp" "src/geometry/point.cpp" "src/util/logger.cpp" "src/algorithms/jarvis_march_cross_product.cpp")

target_include_directories(ConvexHullAlgorithms PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(ConvexHullAlgorithms PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<CXX_COMPILER_ID:MSVC>:/WX>

    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wextra>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wpedantic>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Werror>
)

# Release optimisations
target_compile_options(ConvexHullAlgorithms PRIVATE
    $<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:MSVC>>:/O2>
    $<$<AND:$<CONFIG:Release>,$<NOT:$<CXX_COMPILER_ID:MSVC>>>:-O3>
)
