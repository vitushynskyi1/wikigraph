set(MATH_PATH ${CMAKE_CURRENT_SOURCE_DIR}/math)
add_subdirectory(${MATH_PATH})

add_executable(wikigraph main.cpp)

target_link_libraries(wikigraph PRIVATE math_lib)