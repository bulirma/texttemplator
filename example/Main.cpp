#include <cstddef>
#include <iostream>
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <string>
#include <unistd.h>
#include <vector>

#include "spdlog/common.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/lexer/Common.h"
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

int main() {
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

    std::cout << static_cast<ts_t>(type) << std::endl;
    std::cout << TokenTypeRepr[static_cast<ts_t>(type)] << std::endl;

    return 0;
}
