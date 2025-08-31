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
    src/TextTemplate.cpp

    # Context
    src/variable/Memory.cpp
    src/variable/MemoryPath.cpp
    src/variable/AssocArrVariable.cpp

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

    ## AST parser
    src/ast/parser/ParseUtil.cpp
    src/ast/parser/Operator.cpp
    src/ast/parser/ParseResult.cpp
    src/ast/parser/Parser.cpp
    src/ast/parser/ExpressionParser.cpp
    src/ast/parser/ControlDirectiveParser.cpp

    ## AST structure
    src/ast/node/ContainerNode.cpp
    src/ast/node/TextNode.cpp
    src/ast/node/ForNode.cpp
    src/ast/node/BreakNode.cpp
    src/ast/node/ContinueNode.cpp
    src/ast/node/IfNode.cpp
    src/ast/node/IntNode.cpp
    src/ast/node/IntNode.cpp
    src/ast/node/FloatNode.cpp
    src/ast/node/BoolNode.cpp
    src/ast/node/StrNode.cpp
    src/ast/node/NilNode.cpp
    src/ast/node/VarNode.cpp
    src/ast/node/SumNode.cpp
    src/ast/node/SubtNode.cpp
    src/ast/node/MultNode.cpp
    src/ast/node/DivNode.cpp
    src/ast/node/IntDivNode.cpp
    src/ast/node/ModNode.cpp
    src/ast/node/NotNode.cpp
    src/ast/node/LengthNode.cpp
    src/ast/node/IndexNode.cpp
    src/ast/node/RangeNode.cpp
    src/ast/node/AssignmentNode.cpp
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


add_executable(demo-tree demo/Tree.cpp)
add_executable(demo-shopping-list demo/ShoppingList.cpp)
add_executable(demo-presentation demo/Presentation.cpp)

add_executable(lexer-text-reader_test tests/lexer/TextReader_Test.cpp)
add_executable(lexer-template-comment-reader_test tests/lexer/TemplateCommentReader_Test.cpp)
add_executable(lexer-number-consumer_test tests/lexer/NumberConsumer_Test.cpp)
add_executable(lexer-char-consumer_test tests/lexer/CharConsumer_Test.cpp)
add_executable(lexer-word-consumer_test tests/lexer/WordConsumer_Test.cpp)
add_executable(lexer-control-reader_test tests/lexer/ControlReader_Test.cpp)
add_executable(context-memory_test tests/context/Memory_Test.cpp)
add_executable(parser-expression-parser_test tests/parser/ExpressionParser_Test.cpp)
add_executable(parser-control-directive-parser_test tests/parser/ControlDirectiveParser_Test.cpp)
add_executable(parser-parser_test tests/parser/Parser_Test.cpp)
add_executable(general-texttemplate_test tests/general/TextTemplate_Test.cpp)

target_link_libraries(demo-tree PRIVATE ${LIBRARY_NAME} spdlog)
target_link_libraries(demo-shopping-list PRIVATE ${LIBRARY_NAME} spdlog)
target_link_libraries(demo-presentation PRIVATE ${LIBRARY_NAME} spdlog)

target_link_libraries(lexer-text-reader_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)
target_link_libraries(lexer-template-comment-reader_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)
target_link_libraries(lexer-number-consumer_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)
target_link_libraries(lexer-char-consumer_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)
target_link_libraries(lexer-word-consumer_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)
target_link_libraries(lexer-control-reader_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)
target_link_libraries(context-memory_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)
target_link_libraries(parser-expression-parser_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)
target_link_libraries(parser-control-directive-parser_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)
target_link_libraries(parser-parser_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)
target_link_libraries(general-texttemplate_test PRIVATE ${LIBRARY_NAME} Catch2::Catch2WithMain spdlog)

include(CTest)
include(Catch)

catch_discover_tests(lexer-text-reader_test)
catch_discover_tests(lexer-template-comment-reader_test)
catch_discover_tests(lexer-number-consumer_test)
catch_discover_tests(lexer-char-consumer_test)
catch_discover_tests(lexer-word-consumer_test)
catch_discover_tests(lexer-control-reader_test)
catch_discover_tests(context-memory_test)
catch_discover_tests(parser-expression-parser_test)
catch_discover_tests(parser-control-directive-parser_test)
catch_discover_tests(parser-parser_test)
catch_discover_tests(general-texttemplate_test)
