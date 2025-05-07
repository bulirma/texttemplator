#include <iostream>
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>

#include "texttemplator/Alias.h"
//#include "texttemplator/ast/node/IntDivNode.h"
#include "texttemplator/ast/parser/ExpressionParser.h"
#include "texttemplator/exception/Exception.h"
#include "texttemplator/lexer/Lexer.h"
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/IntVariable.h"


int main() {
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

    root->print_tree(std::cout);
    std::cout << std::endl;

    return 0;
}
