#include "texttemplator/ast/parser/ParseResult.h"
#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>

#include "texttemplator/ast/parser/ControlDirectiveParser.h"
#include "texttemplator/ast/parser/ExpressionParser.h"
#include "texttemplator/exception/Exception.h"
#include "texttemplator/lexer/Lexer.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Memory.h"

TEST_CASE("Control Directive Parser: no end") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test no end logger");
    logger->set_level(spdlog::level::warn);

    std::string nl(NEWLINE);
    std::string template_text = 
/*1*/   "{[" + nl +
/*2*/   "    a = true" + nl +
/*3*/   "    b = true" + nl +
/*4*/   "    c = true" + nl +
/*5*/   "    if (a) {" + nl +
/*6*/   "        x = 1" + nl +
/*7*/   "    } else if (b) {" + nl +
/*8*/   "        if (a) {" + nl +
/*9*/   "            x = 2" + nl +
/*10*/  "        }" + nl +
/*11*/  "    }" + nl +
/*12*/  "    else" + nl +
/*13*/  "]} some text" + nl;
    
    Lexer lexer(default_directives, logger, nl);
    std::unique_ptr<token_list_t> tokens;
    try {
        tokens = lexer.tokenize(template_text);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    std::string structure =
        "assign([2:7]: var([2:5]|B| `a`) = bool([2:9]: true))" + nl +
        "assign([3:7]: var([3:5]|B| `b`) = bool([3:9]: true))" + nl +
        "assign([4:7]: var([4:5]|B| `c`) = bool([4:9]: true))" + nl +
        "if([5:5] (var([5:9]|B| `a`))" + nl +
        "    assign([6:11]: var([6:9]|I| `x`) = int([6:13]: 1))," + nl +
        "else" + nl +
        "    if([7:12] (var([7:16]|B| `b`))" + nl +
        "        if([8:9] (var([8:13]|B| `a`))" + nl +
        "            assign([9:15]: var([9:13]|I| `x`) = int([9:17]: 2))," + nl +
        "        )," + nl +
        "    else" + nl +
        "        container([12:5]" + nl +
        "        )" + nl +
        "    )" + nl +
        ")" + nl;
    
    std::shared_ptr<Memory> memory = std::make_shared<Memory>();

    std::shared_ptr<ExpressionParser> expr_parser = std::make_shared<ExpressionParser>(*tokens, memory, logger);
    ControlDirectiveParser ctl_parser(*tokens, expr_parser, logger);


    node_list_t root;
    ControlDirectiveParserResult result(tokens->end(), YieldResultMeansType::NORMAL, false, false, nullptr);
    try {
        result = ctl_parser.parse(root, tokens->begin() + 1);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    std::stringstream ss;
    try {
        for (auto& n: root) {
            n->print_tree(ss);
            ss << std::endl;
        }
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    
    REQUIRE(ss.str() == structure);
    REQUIRE(result.m_means == YieldResultMeansType::NORMAL);
    REQUIRE(result.m_is_block_end == false);
    REQUIRE(result.m_trim_next_text_node_left == false);
    REQUIRE(result.m_last_subnode != nullptr);
}

TEST_CASE("Control Directive Parser: end") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test end logger");
    logger->set_level(spdlog::level::warn);

    std::string nl(NEWLINE);
    std::string template_text = 
/*1*/   "{[" + nl +
/*2*/   "    a = true" + nl +
/*3*/   "    b = true" + nl +
/*4*/   "    c = true" + nl +
/*5*/   "    end" + nl +
/*6*/   "    if (a) {" + nl +
/*7*/   "        x = 1" + nl +
/*8*/   "    } else if (b) {" + nl +
/*9*/   "        if (a) {" + nl +
/*10*/   "            x = 2" + nl +
/*11*/  "        }" + nl +
/*12*/  "    }" + nl +
/*13*/  "    else" + nl +
/*14*/  "]} some text" + nl;
    
    Lexer lexer(default_directives, logger, nl);
    std::unique_ptr<token_list_t> tokens;
    try {
        tokens = lexer.tokenize(template_text);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    std::string structure =
        "assign([2:7]: var([2:5]|B| `a`) = bool([2:9]: true))" + nl +
        "assign([3:7]: var([3:5]|B| `b`) = bool([3:9]: true))" + nl +
        "assign([4:7]: var([4:5]|B| `c`) = bool([4:9]: true))" + nl;
    
    std::shared_ptr<Memory> memory = std::make_shared<Memory>();

    std::shared_ptr<ExpressionParser> expr_parser = std::make_shared<ExpressionParser>(*tokens, memory, logger);
    ControlDirectiveParser ctl_parser(*tokens, expr_parser, logger);


    node_list_t root;
    ControlDirectiveParserResult result(tokens->end(), YieldResultMeansType::NORMAL, false, false, nullptr);
    try {
        result = ctl_parser.parse(root, tokens->begin() + 1);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    std::stringstream ss;
    try {
        for (auto& n: root) {
            n->print_tree(ss);
            ss << std::endl;
        }
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    
    REQUIRE(ss.str() == structure);
    REQUIRE(result.m_means == YieldResultMeansType::END);
    REQUIRE(result.m_is_block_end == false);
    REQUIRE(result.m_trim_next_text_node_left == false);
    REQUIRE(result.m_last_subnode == nullptr);
}

TEST_CASE("Control Directive Parser: only end") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test only logger");
    logger->set_level(spdlog::level::warn);

    std::string nl(NEWLINE);
    std::string template_text = "{[ end -]}";
    
    Lexer lexer(default_directives, logger, nl);
    std::unique_ptr<token_list_t> tokens;
    try {
        tokens = lexer.tokenize(template_text);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    std::string structure = "";
    
    std::shared_ptr<Memory> memory = std::make_shared<Memory>();

    std::shared_ptr<ExpressionParser> expr_parser = std::make_shared<ExpressionParser>(*tokens, memory, logger);
    ControlDirectiveParser ctl_parser(*tokens, expr_parser, logger);


    node_list_t root;
    ControlDirectiveParserResult result(tokens->end(), YieldResultMeansType::NORMAL, false, false, nullptr);
    try {
        result = ctl_parser.parse(root, tokens->begin() + 1);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    std::stringstream ss;
    try {
        for (auto& n: root) {
            n->print_tree(ss);
            ss << std::endl;
        }
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    
    REQUIRE(ss.str() == structure);
    REQUIRE(result.m_means == YieldResultMeansType::END);
    REQUIRE(result.m_is_block_end);
    REQUIRE(result.m_trim_next_text_node_left);
    REQUIRE(result.m_last_subnode == nullptr);
}
