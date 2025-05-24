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
    logger->set_level(spdlog::level::info);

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
    
    Lexer lexer(default_directives, logger);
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
        "        containter([12:5]" + nl +
        "        )" + nl +
        "    )" + nl +
        ")" + nl;
    
    std::shared_ptr<Memory> memory = std::make_shared<Memory>();

    //logger->set_level(spdlog::level::trace);
    //Parser parser(*tokens, memory, logger);
    std::shared_ptr<ExpressionParser> expr_parser = std::make_shared<ExpressionParser>(*tokens, memory, logger);
    ControlDirectiveParser ctl_parser(*tokens, expr_parser, logger);


    node_list_t root;
    //ControlDirectiveParserResult result = ctl_parser.parse(root, tokens->begin() + 1);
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
    logger->set_level(spdlog::level::info);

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
    
    Lexer lexer(default_directives, logger);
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

    //logger->set_level(spdlog::level::trace);
    //Parser parser(*tokens, memory, logger);
    std::shared_ptr<ExpressionParser> expr_parser = std::make_shared<ExpressionParser>(*tokens, memory, logger);
    ControlDirectiveParser ctl_parser(*tokens, expr_parser, logger);


    node_list_t root;
    //ControlDirectiveParserResult result = ctl_parser.parse(root, tokens->begin() + 1);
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
    logger->set_level(spdlog::level::info);

    std::string nl(NEWLINE);
    std::string template_text = "{[ end -]}";
    
    Lexer lexer(default_directives, logger);
    std::unique_ptr<token_list_t> tokens;
    try {
        tokens = lexer.tokenize(template_text);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    std::string structure = "";
    
    std::shared_ptr<Memory> memory = std::make_shared<Memory>();

    //logger->set_level(spdlog::level::trace);
    //Parser parser(*tokens, memory, logger);
    std::shared_ptr<ExpressionParser> expr_parser = std::make_shared<ExpressionParser>(*tokens, memory, logger);
    ControlDirectiveParser ctl_parser(*tokens, expr_parser, logger);


    node_list_t root;
    //ControlDirectiveParserResult result = ctl_parser.parse(root, tokens->begin() + 1);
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

//ControlDirectiveParserResult ControlDirectiveParser::parse(node_list_t& container_body,
//                                                           const_token_list_it_t begin) {
//    const_token_list_it_t end = find_control_block_end(m_tokens, begin);
//    if (end == m_tokens.end()) {
//        // TODO: error
//    }
//    ContainerNode* last_subnode = nullptr;
//    std::stack<node_list_t*> level_bodies;
//    node_list_t* current_body = &container_body;
//    auto it = begin;
//    bool found_end = false;
//    if (it->get()->type() == TokenType::END) {
//        found_end = true;
//        ++it;
//    }
//    while (it != end) {
//        if (it == m_tokens.end()) {
//            // TODO: error
//        }
//        it = ignore_newlines(m_tokens, it);
//        TokenType type = it->get()->type();
//        switch (type) {
//            case TokenType::TRIM_BLOCK_CLOSE:
//            case TokenType::BLOCK_CLOSE:
//                continue;
//            case TokenType::IF: {
//                it = parse_if_header(*current_body, it + 1);
//                TokenType open_type = it->get()->type();
//                IfNode* if_node = dynamic_cast<IfNode*>((*current_body)[current_body->size() - 1].get());
//                if (open_type == TokenType::BRACE_OPEN) {
//                    level_bodies.push(current_body);
//                    current_body = &if_node->m_body;
//                } else if (open_type != TokenType::TRIM_BLOCK_OPEN && open_type != TokenType::BLOCK_CLOSE) {
//                    // TODO: error
//                } else {
//                    last_subnode = if_node;
//                }
//                break;
//            }
//            case TokenType::ELSE: {
//                Node* node = dynamic_cast<Node*>(container_body[container_body.size() - 1].get());
//                if (node->type() != NodeType::IF) {
//                    // TODO: syntax error
//                }
//                IfNode* if_node = dynamic_cast<IfNode*>(node);
//                bool else_if = false;
//                if ((it + 1)->get()->type() == TokenType::IF) {
//                    else_if = true;
//                    node_list_t node_list;
//                    it = parse_if_header(node_list, it + 1, true);
//                    if_node->m_else = std::unique_ptr<ContainerNode>(
//                        dynamic_cast<ContainerNode*>(node_list[0].release()));
//                } else {
//                    std::unique_ptr<ContainerNode> container =
//                        std::make_unique<ContainerNode>(m_logger, Position::from_token(*(it->get())));
//                    if_node->m_else = std::move(container);
//                    it = ignore_newlines(m_tokens, it + 1);
//                }
//                TokenType open_type = it->get()->type();
//                if (open_type == TokenType::BRACE_OPEN) {
//                    it = parse_statements(if_node->m_body, it + 1, last_subnode);
//                } else if (open_type != TokenType::TRIM_BLOCK_OPEN && open_type != TokenType::BLOCK_CLOSE) {
//                    // TODO: error
//                } else {
//                    last_subnode = if_node->m_else.get();
//                }
//                break;
//            }
//            case TokenType::FOR: {
//                it = parse_for_header(container_body, it + 1, true);
//                TokenType open_type = it->get()->type();
//                ForNode* for_node = dynamic_cast<ForNode*>(container_body[container_body.size() - 1].get());
//                if (open_type == TokenType::BRACE_OPEN) {
//                    it = parse_statements(for_node->m_body, it + 1, last_subnode);
//                } else if (open_type != TokenType::TRIM_BLOCK_OPEN && open_type != TokenType::BLOCK_CLOSE) {
//                    // TODO: error
//                } else {
//                    last_subnode = for_node;
//                }
//                break;
//            }
//            case TokenType::IDENTIFIER:
//            case TokenType::INT_LIT:
//            case TokenType::FLOAT_LIT:
//            case TokenType::BOOL_LIT:
//            case TokenType::STRING_LIT:
//            case TokenType::FLOAT_INF:
//            case TokenType::FLOAT_NAN: {
//                const_token_list_it_t expr_end = find_expr_end(m_tokens, it + 1);
//                std::unique_ptr<ExprNode> expr_node = m_expression_parser->parse(it + 1, expr_end);
//                container_body.push_back(std::move(expr_node));
//                it = expr_end;
//                break;
//            }
//            default:
//                // TODO: error
//                break;
//        }
//    }
//    bool trim = it->get()->type() == TokenType::TRIM_BLOCK_CLOSE;
//    return ControlDirectiveParserResult(it + 1, found_end, trim, last_subnode);
//}
