cmake_minimum_required(VERSION 3.28)

project(idx_lst LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY
    "${CMAKE_SOURCE_DIR}/lib"
)

add_library(idx_list_lib STATIC
    src/List.cpp
)

target_include_directories(idx_list_lib PUBLIC
    "${CMAKE_SOURCE_DIR}/include"
)

add_executable(list_builder apps/list_builder.cpp)
add_executable(index_builder apps/index_builder.cpp)

target_link_libraries(list_builder PRIVATE idx_list_lib)
target_link_libraries(index_builder PRIVATE idx_list_lib)
