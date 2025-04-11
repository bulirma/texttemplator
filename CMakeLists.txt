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
    src/Alias.cpp
    src/Context.cpp

    # TextTemplate
    #src/Context.cpp

    # Lexer
    src/lexer/Lexer.cpp
    src/lexer/TemplateDirectives.cpp
    src/lexer/Token.cpp
    src/lexer/ControlReader.cpp
    src/lexer/TextReader.cpp
    src/lexer/TemplateCommentReader.cpp
    src/lexer/CharConsumer.cpp
    src/lexer/NumberConsumer.cpp
    src/lexer/WordConsumer.cpp

    # AST
    src/ast/node/ForNode.cpp
    src/ast/node/SumNode.cpp
    src/ast/node/IndexNode.cpp
    src/ast/node/RangeNode.cpp
)

include(FetchContent)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.15.1
)

FetchContent_Declare(
    catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.0
)

FetchContent_MakeAvailable(spdlog)
FetchContent_MakeAvailable(catch2)

add_library(${LIBRARY_NAME} STATIC ${LIBRARY_SOURCES})
target_include_directories(${LIBRARY_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
set_target_properties(${LIBRARY_NAME} PROPERTIES VERSION ${PROJECT_VERSION})

target_link_libraries(${LIBRARY_NAME} PRIVATE spdlog)


add_executable(example example/Main.cpp)
add_executable(lexerreader_test tests/lexer/TextReader_Test.cpp)

target_link_libraries(example PRIVATE ${LIBRARY_NAME})
target_link_libraries(lexerreader_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(lexerreader_test)
