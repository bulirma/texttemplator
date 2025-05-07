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
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/IntVariable.h"


TEST_CASE("Expression Parser") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test logger");
    logger->set_level(spdlog::level::info);

    std::string expression_text = "{[ result = 3 * (number - 5) // 2 ]}";
    
    Lexer lexer(default_directives, logger);
    std::unique_ptr<token_list_t> tokens;
    try {
        tokens = lexer.tokenize(expression_text);
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    
    AssocArrVariable memory;
    memory.set_var("number", std::make_unique<IntVariable>("number", 0));

    logger->set_level(spdlog::level::trace);
    ExpressionParser expr_parser(*tokens, memory, logger);

    std::unique_ptr<ExprNode> root;
    try {
        root = expr_parser.parse(tokens->begin() + 1, tokens->end() - 1);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    std::string structure = "assign([1:11]: var([1:4]|U| `result`) = mult([1:15]: int([1:13]: 3) * intdiv([1:30]: subt([1:25]: var([1:18]|I| `number`) - int([1:27]: 5)) // int([1:33]: 2))))";

    // structure: i(h('result') = g(a(3) * f(d(b('number') - c(5)) // e(2))))

    //std::unique_ptr<ExprNode> a = std::make_unique<IntNode>(logger, Position(13, 1), 3);
    //std::unique_ptr<ExprNode> b = std::make_unique<VarNode>(logger, Position(18, 1), memory.get_var("number"));
    //std::unique_ptr<ExprNode> c = std::make_unique<IntNode>(logger, Position(27, 1), 5);
    //std::unique_ptr<ExprNode> d = std::make_unique<SubtNode>(logger, Position(25, 1), std::move(b), std::move(c));
    //std::unique_ptr<ExprNode> e = std::make_unique<IntNode>(logger, Position(33, 1), 2);
    //std::unique_ptr<ExprNode> f = std::make_unique<IntDivNode>(logger, Position(30, 1), std::move(d), std::move(e));
    //std::unique_ptr<ExprNode> g = std::make_unique<MultNode>(logger, Position(15, 1), std::move(a), std::move(f));
    //std::unique_ptr<ExprNode> h = std::make_unique<VarNode>(logger, Position(4, 1), memory.get_var("result"));
    //std::unique_ptr<ExprNode> i =
    //    std::make_unique<AssignmentNode>(logger, Position(11, 1), memory, std::move(h), std::move(g));

    //REQUIRE(root->equal_tree(*i));
    
    std::stringstream ss;
    root->print_tree(ss);
    REQUIRE(ss.str() == structure);
}
