#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>

#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/exception/Exception.h"
#include "texttemplator/lexer/Lexer.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/AssocArrVariable.h"

TEST_CASE("Expression Parser") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test logger");
    logger->set_level(spdlog::level::info);

    std::string nl(NEWLINE);
    std::string template_text = 
        "numbers from 1 to 10:" + nl +
        "{[ for (i = 1, i <= 10, i = i + 1) ]}" + nl +
        "- {{ i }} ({{ number_names[i] }})" + nl +
        "{[ end ]}" + nl +
        "(end of template here - this message is not mandatory)";

    // structure: 
    // x(
    //     x(<text>),
    //     x(for (x(x('i') = x(0)), x(x('i') <= x(10)), x(x('i') = x(x('i') + x(1)))),
    //         x(<text>),
    //         x('i'),
    //         x(<text>),
    //         x(x('number_names')[x('i')]),
    //         x(<text>)
    //     ),
    //     x(<text>)
    // )

    std::string structure = 
        "container(" + nl +
        "";
    
    Lexer lexer(default_directives, logger);
    std::unique_ptr<token_list_t> tokens;
    try {
        tokens = lexer.tokenize(template_text);
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    
    AssocArrVariable memory;

    logger->set_level(spdlog::level::trace);
    Parser parser(*tokens, memory, logger);

    std::unique_ptr<ExprNode> root;
    try {
        //root = parser.parse(tokens->begin() + 1, tokens->end() - 1);
    } catch (const Exception& e) {
        logger->error(e.what());
    }
}
