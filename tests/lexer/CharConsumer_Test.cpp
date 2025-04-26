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
#include "texttemplator/lexer/CharConsumer.h"


bool compare_positions(const TextPosition& p1, const TextPosition& p2) {
    return p1.m_line == p2.m_line
        && p1.m_index == p2.m_index
        && p1.m_column == p2.m_column;
}

TEST_CASE("Lexer Char Consumer: sum operator") {
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Sum operator test logger");
    logger->set_level(spdlog::level::trace);

    std::string text = "+ 2";
    std::vector<std::unique_ptr<Token>> generated_token_list;
    TextPosition end;
    end.m_index = 1;
    end.m_column = 2;
    end.m_line = 1;
    TextPosition position;
    Token expected(TokenType::SUM_OP, 1, 1);
    CharConsumer consumer(&generated_token_list, text, logger);
    TokenType type = consumer.consume(position);

    REQUIRE(type == expected.type());
    REQUIRE(*static_cast<IntLitToken*>(generated_token_list[0].get()) == expected);
    REQUIRE(compare_positions(position, end));
}

TEST_CASE("Lexer Char Consumer: undefined") {
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Undefined test logger");
    logger->set_level(spdlog::level::trace);

    std::string text = "?";
    std::vector<std::unique_ptr<Token>> generated_token_list;
    TextPosition end;
    end.m_index = 0;
    end.m_column = 1;
    end.m_line = 1;
    TextPosition position;
    CharConsumer consumer(&generated_token_list, text, logger);
    TokenType type = consumer.consume(position);

    REQUIRE(type == TokenType::UNDEFINED);
    REQUIRE(generated_token_list.size() == 0);
    REQUIRE(compare_positions(position, end));
}

