cmake_minimum_required(VERSION 3.28)

project(docx_analyzer)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(docx_analyzer
    apps/main.cpp
    src/DocxAnalyzer.cpp
)

target_include_directories(docx_analyzer PRIVATE
    include
)
