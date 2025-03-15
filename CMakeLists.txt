cmake_minimum_required(VERSION 3.29)

set(CMAKE_CXX_STANDARD 20)

project(
    texttemplator
    VERSION 0.1.0
    LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Library settings
set(LIBRARY_NAME "${PROJECT_NAME}")
set(LIBRARY_SOURCES
    src/Util.cpp
)

include(FetchContent)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.15.1
)

FetchContent_MakeAvailable(spdlog)

add_library(${LIBRARY_NAME} STATIC ${LIBRARY_SOURCES})
target_include_directories(${LIBRARY_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
set_target_properties(${LIBRARY_NAME} PROPERTIES VERSION ${PROJECT_VERSION})

target_link_libraries(${LIBRARY_NAME} PRIVATE spdlog)


add_executable(example
    example/Main.cpp
)

target_link_libraries(example PRIVATE ${LIBRARY_NAME} spdlog)
