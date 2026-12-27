cmake_minimum_required(VERSION 3.16)
project(NEURONIX_RoboGames_2027 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(neuronix_algorithms src/line_fit.cpp)
target_include_directories(neuronix_algorithms PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(neuronix_tests tests/line_fit_test.cpp)
target_link_libraries(neuronix_tests PRIVATE neuronix_algorithms)

enable_testing()
add_test(NAME neuronix_tests COMMAND neuronix_tests)
