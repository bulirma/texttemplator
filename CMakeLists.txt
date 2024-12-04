cmake_minimum_required(VERSION 3.30)

project(
    texttemplator
    VERSION 0.1.0
    LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Library settings
set(LIBRARY_NAME "${PROJECT_NAME}")
set(LIBRARY_SOURCES
    src/TextTemplate.cpp
    src/lexer/TemplateDirectives.cpp
    src/lexer/Token.cpp
    src/lexer/Lexer.cpp
    src/Util.cpp
)

add_library(${LIBRARY_NAME} STATIC ${LIBRARY_SOURCES})
target_include_directories(${LIBRARY_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
set_target_properties(${LIBRARY_NAME} PROPERTIES VERSION ${PROJECT_VERSION})

# Example executable settings
add_executable(example
    example/Main.cpp
)

target_link_libraries(example PRIVATE ${LIBRARY_NAME})
