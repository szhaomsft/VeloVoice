# Tests placeholder
# TODO: Add unit tests with a testing framework

add_executable(test_pipeline test_pipeline.cpp)
target_link_libraries(test_pipeline PRIVATE velovoice_core)
target_include_directories(test_pipeline PRIVATE ${CMAKE_SOURCE_DIR}/src)
add_test(NAME pipeline_test COMMAND test_pipeline)
