# Test tool
add_executable(velovoice_test velovoice_test.cpp)
target_link_libraries(velovoice_test PRIVATE velovoice_core)
target_include_directories(velovoice_test PRIVATE ${CMAKE_SOURCE_DIR}/src)

# Diagnostic tool
add_executable(diag diag.cpp)
target_link_libraries(diag PRIVATE velovoice_core)
target_include_directories(diag PRIVATE ${CMAKE_SOURCE_DIR}/src)
