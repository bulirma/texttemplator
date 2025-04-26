#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include <cstddef>
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <string>
#include <unistd.h>
#include <vector>

#include "texttemplator/exception/ParseException.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/ControlReader.h"
#include "texttemplator/lexer/TemplateDirectives.h"


bool compare_positions(const TextPosition& p1, const TextPosition& p2) {
    return p1.m_line == p2.m_line
        && p1.m_index == p2.m_index
        && p1.m_column == p2.m_column;
}

bool compare_token_lists(const std::vector<std::unique_ptr<Token>>& tl1,
                         const std::vector<std::unique_ptr<Token>>& tl2) {
    if (tl1.size() != tl2.size()) { return false; }
    for (std::size_t i = 0; i < tl1.size(); ++i) {
        if (*(tl1[i].get()) != *(tl2[i].get())) {
            return false;
        }
    }
    return true;
}


TEST_CASE("Lexer Control Reader") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test logger");
    logger->set_level(spdlog::level::trace);

    std::string nl(NEWLINE);
    std::string text =
        "for (i = 0, i < 1_234, i = i + 1) {" + nl +
        "    -- this is comment" + nl + nl +
        "    if (a != b and n >= m) { c[i] = true }" + nl + nl +
        "    s = s + 'string'" + nl +
        "} -]}" + nl + 
        nl + "this is text content and should be trimmed from left";
    std::string i = "i";
    std::string a = "a";
    std::string b = "b";
    std::string c = "c";
    std::string m = "m";
    std::string n = "n";
    std::string s = "s";
    std::string str = "string";
    std::vector<std::unique_ptr<Token>> expected_token_list;
    expected_token_list.push_back(std::make_unique<Token>(TokenType::FOR, 1, 1));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::PARENTH_OPEN, 1, 5));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 1, 6, i));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::ASSIGNMENT_OP, 1, 8));
    expected_token_list.push_back(std::make_unique<IntLitToken>(1, 10, 0));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::COMMA_DELIM, 1, 11));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 1, 13, i));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::LT_OP, 1, 15));
    expected_token_list.push_back(std::make_unique<IntLitToken>(1, 17, 1234));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::COMMA_DELIM, 1, 22));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 1, 24, i));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::ASSIGNMENT_OP, 1, 26));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 1, 28, i));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::SUM_OP, 1, 30));
    expected_token_list.push_back(std::make_unique<IntLitToken>(1, 32, 1));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::PARENTH_CLOSE, 1, 33));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::BRACE_OPEN, 1, 35));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::NEWLINE, 1, 36));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::NEWLINE, 2, 23));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::NEWLINE, 3, 1));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::IF, 4, 5));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::PARENTH_OPEN, 4, 8));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 4, 9, a));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::NEQ_OP, 4, 11));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 4, 14, b));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::AND_OP, 4, 16));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 4, 20, n));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::GEQ_OP, 4, 22));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 4, 25, m));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::PARENTH_CLOSE, 4, 26));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::BRACE_OPEN, 4, 28));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 4, 30, c));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::BRACKET_OPEN, 4, 31));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 4, 32, i));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::BRACKET_CLOSE, 4, 33));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::ASSIGNMENT_OP, 4, 35));
    expected_token_list.push_back(std::make_unique<BoolLitToken>(4, 37, true));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::BRACE_CLOSE, 4, 42));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::NEWLINE, 4, 43));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::NEWLINE, 5, 1));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 6, 5, s));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::ASSIGNMENT_OP, 6, 7));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 6, 9, s));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::SUM_OP, 6, 11));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::STRING_LIT, 6, 13, str));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::NEWLINE, 6, 21));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::BRACE_CLOSE, 7, 1));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::TRIM_BLOCK_CLOSE, 7, 3));
    std::vector<std::unique_ptr<Token>> generated_token_list;
    TextPosition end;
    end.m_index = 130;
    end.m_column = 6;
    end.m_line = 7;
    TextPosition position;
    ControlReader reader(position, &generated_token_list, text, logger,
                         default_directives.block_end(),
                         default_directives.expression_end());
    Environment env = reader.read();

    //logger->info("got end position: {0} ({1}:{2})", position.m_index, position.m_line, position.m_column);

    REQUIRE(compare_positions(position, end));
    REQUIRE(env == Environment::TEXT);
    REQUIRE(compare_token_lists(generated_token_list, expected_token_list));

}

TEST_CASE("Lexer Control Reader: undefined token") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test undefined logger");
    logger->set_level(spdlog::level::trace);

    std::string text = "l[#l - 1] ~ ?";
    std::string l = "l";
    std::vector<std::unique_ptr<Token>> expected_token_list;
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 1, 1, l));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::BRACKET_OPEN, 1, 2));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::LENGTH_OP, 1, 3));
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER, 1, 4, l));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::SUBT_OP, 1, 6));
    expected_token_list.push_back(std::make_unique<IntLitToken>(1, 8, 1));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::BRACKET_CLOSE, 1, 9));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::MATCH_OP, 1, 11));
    std::vector<std::unique_ptr<Token>> generated_token_list;
    TextPosition end;
    end.m_index = 12;
    end.m_column = 13;
    end.m_line = 1;
    TextPosition position;
    ControlReader reader(position, &generated_token_list, text, logger,
                         default_directives.block_end(),
                         default_directives.expression_end());


    ParseException expected_exception = ParseException::tokenization_error_undefined_token(end);
    bool catches = false;

    try {
        reader.read();
    } catch (const ParseException& e) {
        REQUIRE(e.what() == expected_exception.what());
        catches = true;
    }

    REQUIRE(catches);
    REQUIRE(compare_positions(position, end));
    REQUIRE(compare_token_lists(generated_token_list, expected_token_list));

}
