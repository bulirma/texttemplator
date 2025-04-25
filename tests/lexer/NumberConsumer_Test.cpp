#include <iostream>
#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <string>
#include <unistd.h>
#include <vector>

#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/NumberConsumer.h"


bool compare_positions(const TextPosition& p1, const TextPosition& p2) {
    return p1.m_line == p2.m_line
        && p1.m_index == p2.m_index
        && p1.m_column == p2.m_column;
}

bool compare_tokens(const Token* t1, const Token* t2) {
    return t1->type() == t2->type()
        && t1->line() == t2->line()
        && t1->start_column() == t2->start_column();
}

bool compare_int_lit_tokens(const IntLitToken* t1, const IntLitToken* t2) {
    return compare_tokens(t1, t2) && t1->value() == t2->value();
}

bool compare_float_lit_tokens(const FloatLitToken* t1, const FloatLitToken* t2) {
    bool equal = fabs(t1->value() - t2->value()) < std::numeric_limits<dbl_t>::epsilon();
    return compare_tokens(t1, t2) && equal;
}

TEST_CASE("Lexer Number Consumer: int literal") {
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Int test logger");
    logger->set_level(spdlog::level::trace);

    std::string text = "1234567890";
    std::vector<std::unique_ptr<Token>> generated_token_list;
    TextPosition end;
    end.m_index = 10;
    end.m_column = 11;
    end.m_line = 1;
    TextPosition position;
    IntLitToken expected(1, 1, 1234567890);
    NumberConsumer consumer(&generated_token_list, text);
    TokenType type = consumer.consume(position);

    REQUIRE(compare_int_lit_tokens(static_cast<IntLitToken*>(generated_token_list[0].get()), &expected));
    REQUIRE(compare_positions(position, end));
    REQUIRE(type == TokenType::INT_LIT);
}

TEST_CASE("Lexer Number Consumer: underscored int literal") {
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Underscored int test logger");
    logger->set_level(spdlog::level::trace);

    std::string text = "1_234_567_890";
    std::vector<std::unique_ptr<Token>> generated_token_list;
    TextPosition end;
    end.m_index = 13;
    end.m_column = 14;
    end.m_line = 1;
    TextPosition position;
    IntLitToken expected(1, 1, 1234567890);
    NumberConsumer consumer(&generated_token_list, text);
    TokenType type = consumer.consume(position);

    REQUIRE(compare_int_lit_tokens(static_cast<IntLitToken*>(generated_token_list[0].get()), &expected));
    REQUIRE(compare_positions(position, end));
    REQUIRE(type == TokenType::INT_LIT);
}

TEST_CASE("Lexer Number Consumer: float literal") {
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Float test logger");
    logger->set_level(spdlog::level::trace);

    std::string text = "3.14 -";
    std::vector<std::unique_ptr<Token>> generated_token_list;
    TextPosition end;
    end.m_index = 4;
    end.m_column = 5;
    end.m_line = 1;
    TextPosition position;
    FloatLitToken expected(1, 1, 3.14);
    NumberConsumer consumer(&generated_token_list, text);
    TokenType type = consumer.consume(position);

    REQUIRE(compare_float_lit_tokens(static_cast<FloatLitToken*>(generated_token_list[0].get()), &expected));
    REQUIRE(compare_positions(position, end));
    REQUIRE(type == TokenType::FLOAT_LIT);
}

TEST_CASE("Lexer Number Consumer: undefined") {
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Undefined test logger");
    logger->set_level(spdlog::level::trace);

    std::string text = "x3";
    std::vector<std::unique_ptr<Token>> generated_token_list;
    TextPosition end;
    end.m_index = 0;
    end.m_column = 1;
    end.m_line = 1;
    TextPosition position;
    FloatLitToken expected(1, 1, 3.14);
    NumberConsumer consumer(&generated_token_list, text);
    TokenType type = consumer.consume(position);

    REQUIRE(type == TokenType::UNDEFINED);
    REQUIRE(generated_token_list.size() == 0);
    REQUIRE(compare_positions(position, end));
}

