#include <cstddef>
#include <iostream>
#include <memory>
#include <ostream>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <string>
#include <unistd.h>
#include <vector>

#include "texttemplator/exception/ParseException.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"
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
    //if (tl1.size() != tl2.size()) { return false; }
    for (std::size_t i = 0; i < tl1.size(); ++i) {
        const Token& left = *(tl1[i].get());
        const Token& right = *(tl2[i].get());
        //std::cout << "---" << std::endl;
        //std::cout << left << std::endl;
        //std::cout << right << std::endl;
        //std::cout << "---" << std::endl;
        if (left != right) {
            return false;
        }
    }
    return true;
}


int main() {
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

    //logger->info("got end position: {0} ({1}:{2})", position.m_index, position.m_line, position.m_column);

    ParseException expected_exception = ParseException::tokenization_error_undefined_token(end);
    bool catches = false;

    try {
        reader.read();
    } catch (const ParseException& e) {
        std::cout << (e.what() == expected_exception.what()) << std::endl;
        catches = true;
    }

    std::cout << catches << std::endl;
    std::cout << compare_positions(position, end) << std::endl;
    std::cout << compare_token_lists(generated_token_list, expected_token_list) << std::endl;

    return 0;
}
