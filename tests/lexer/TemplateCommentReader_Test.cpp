#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include <cstddef>
#include <iostream>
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
#include "texttemplator/lexer/TemplateCommentReader.h"
#include "texttemplator/lexer/TemplateDirectives.h"
#include "texttemplator/lexer/TokenTextRepr.h"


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

bool compare_token_lists(const std::vector<std::unique_ptr<Token>>& tl1,
                         const std::vector<std::unique_ptr<Token>>& tl2) {
    if (tl1.size() != tl2.size()) { return false; }
    for (std::size_t i = 0; i < tl1.size(); ++i) {
        if (!compare_tokens(tl1[i].get(), tl2[i].get())) {
            return false;
        }
    }
    return true;
}

TEST_CASE("Lexer Template Comment Reader") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test logger");
    logger->set_level(spdlog::level::trace);

    std::string content_text = "this is some comment";
    std::string text = content_text + std::string(1, MINUS_CHAR) + default_directives.comment_end();
    std::vector<std::unique_ptr<Token>> expected_token_list;
    expected_token_list.push_back(std::make_unique<Token>(TokenType::TRIM_TMPL_COMMENT_CLOSE, 1, 21));
    std::vector<std::unique_ptr<Token>> generated_token_list;
    TextPosition end;
    end.m_index = 23;
    end.m_column = 24;
    end.m_line = 1;
    TextPosition position;
    TemplateCommentReader reader(position, &generated_token_list, text, logger,
                                 default_directives.comment_end());
    Environment env = reader.read();

    REQUIRE(compare_positions(position, end));
    REQUIRE(env == Environment::TEXT);
    REQUIRE(compare_token_lists(generated_token_list, expected_token_list));

}

