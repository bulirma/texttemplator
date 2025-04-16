#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include <cstddef>
#include <iostream>
#include <memory>
#include <spdlog/spdlog.h>
#include <string>
#include <unistd.h>
#include <vector>

#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/TextReader.h"
#include "texttemplator/lexer/Token.h"

bool compare_positions(const Position& p1, const Position& p2) {
    return p1.m_line == p2.m_line
        && p1.m_index == p2.m_index
        && p1.m_column == p2.m_column;
}

bool compare_tokens(const Token* t1, const Token* t2) {
    //std::cout << TokenTypeRepr[static_cast<std::size_t>(t1->type())] << " " << t1->line() << " " << t1->start_column() << std::endl;
    //std::cout << TokenTypeRepr[static_cast<std::size_t>(t2->type())] << " " << t2->line() << " " << t2->start_column() << std::endl;
    return t1->type() == t2->type()
        && t1->line() == t2->line()
        && t1->start_column() == t2->start_column();
}

bool compare_token_lists(const std::vector<std::unique_ptr<Token>>& tl1,
                         const std::vector<std::unique_ptr<Token>>& tl2) {
    //std::cout << tl1.size() << " " << tl2.size() << std::endl;
    if (tl1.size() != tl2.size()) { return false; }
    for (std::size_t i = 0; i < tl1.size(); ++i) {
        if (!compare_tokens(tl1[i].get(), tl2[i].get())) {
            return false;
        }
    }
    return true;
}

TEST_CASE("Lexer Text Reader") {
    std::string cmn = "{%";
    std::string ctl = "{[";
    std::string exp = "{{";
    std::string content_text = "this is some text % with }} special symbols - !~ 3.4";
    std::string text = content_text + exp;
    std::vector<std::unique_ptr<Token>> expected_token_list;
    expected_token_list.push_back(std::make_unique<TextContentToken>(TokenType::TEXT, 1, 1, content_text));
    expected_token_list.push_back(std::make_unique<Token>(TokenType::EXPR_OPEN, 1, 53));
    std::vector<std::unique_ptr<Token>> generated_token_list;
    Position end;
    end.m_index = 54;
    end.m_column = 55;
    end.m_line = 1;
    Position position;
    std::shared_ptr<spdlog::logger> logger = std::make_shared<spdlog::logger>("test logger");
    TextReader reader(position, &generated_token_list, text, logger, cmn, ctl, exp);
    Environment env = reader.read();
    //std::cout << position.m_index << " " << position.m_line << " " << position.m_column << std::endl;

    REQUIRE(compare_positions(position, end));
    REQUIRE(env == Environment::CONTROL);
    REQUIRE(compare_token_lists(generated_token_list, expected_token_list));

}
