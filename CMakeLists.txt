cmake_minimum_required(VERSION 3.16)
project(KKT_COLVER LANGUAGES CXX)

find_package(Eigen3 3.4 REQUIRED CONFIG)

add_library(kkt_solver INTERFACE)
target_include_directories(kkt_solver INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(kkt_solver INTERFACE cxx_std_17)
target_link_libraries(kkt_solver INTERFACE Eigen3::Eigen)

add_executable(kkt_example EXCLUDE_FROM_ALL examples/kkt_example.cpp)
target_link_libraries(kkt_example PRIVATE kkt_solver)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)
    add_executable(cgs_test test/cgs_test.cpp test/kkt_test.cpp)
    target_link_libraries(cgs_test PRIVATE kkt_solver GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(cgs_test)
endif()

find_package(Python3 QUIET COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND)
    set(KKT_GRAPH "${CMAKE_CURRENT_SOURCE_DIR}/graph/kkt_control.png")
    add_custom_target(kkt_plot
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/scripts/plot_kkt.py"
            "$<TARGET_FILE:kkt_example>" --output "${KKT_GRAPH}"
        DEPENDS kkt_example
        BYPRODUCTS "${KKT_GRAPH}"
        VERBATIM)
endif()
