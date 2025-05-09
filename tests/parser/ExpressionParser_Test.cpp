#include <sstream>
#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>

#include "texttemplator/Alias.h"
//#include "texttemplator/ast/node/AssignmentNode.h"
//#include "texttemplator/ast/node/IntDivNode.h"
//#include "texttemplator/ast/node/IntNode.h"
//#include "texttemplator/ast/node/MultNode.h"
//#include "texttemplator/ast/node/SubtNode.h"
//#include "texttemplator/ast/node/VarNode.h"
#include "texttemplator/ast/parser/ExpressionParser.h"
#include "texttemplator/exception/Exception.h"
#include "texttemplator/lexer/Lexer.h"
#include "texttemplator/variable/Memory.h"


TEST_CASE("Expression Parser") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test logger");
    logger->set_level(spdlog::level::info);

    std::string expression_text = "{[ result = a = b = 3 * (number - 5) // 2 ]}";
    
    Lexer lexer(default_directives, logger);
    std::unique_ptr<token_list_t> tokens;
    try {
        tokens = lexer.tokenize(expression_text);
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    
    std::shared_ptr<Memory> memory = std::make_shared<Memory>();
    std::string number_name = "number";
    memory->new_int_var(number_name, 0);

    logger->set_level(spdlog::level::trace);
    ExpressionParser expr_parser(*tokens, memory, logger);

    std::unique_ptr<ExprNode> root;
    try {
        root = expr_parser.parse(tokens->begin() + 1, tokens->end() - 1);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    std::string structure = "assign([1:11]: var([1:4]|I| `result`) = assign([1:15]: var([1:13]|I| `a`) = assign([1:19]: var([1:17]|I| `b`) = mult([1:23]: int([1:21]: 3) * intdiv([1:38]: subt([1:33]: var([1:26]|I| `number`) - int([1:35]: 5)) // int([1:41]: 2))))))";

    
    std::stringstream ss;
    root->print_tree(ss);
    REQUIRE(ss.str() == structure);
}
