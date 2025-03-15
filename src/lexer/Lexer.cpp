#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <utility>

#include "texttemplator/lexer/Lexer.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/Util.h"


TokenizationResult::TokenizationResult(): success_(true) {}

TokenizationResult::TokenizationResult(std::size_t line, std::size_t column):
    line_(line), column_(column), success_(false) {}

Lexer::Lexer(const TemplateDirectives& template_directives):
    template_directives_(template_directives), token_list_(), current_line_(0), current_column_(0),
    environment_(Environment::TEXT) {}

Lexer::Lexer(TemplateDirectives&& template_directives):
    template_directives_(std::move(template_directives)), token_list_(), current_line_(0), current_column_(0),
    environment_(Environment::TEXT) {}


TokenizationResult Lexer::tokenize(const std::string& text_template_text) {
    current_line_ = 1;
    current_column_ = 1;

    std::size_t text_length = text_template_text.size();

    std::size_t end = 0;

    environment_ = Environment::TEXT;

    bool control_block_success = true;

    for (std::size_t index = 0; index < text_length;) {
        switch (environment_) {
            case Environment::TEXT:
                consume_text_block_(text_template_text, index, end);
                break;
            case Environment::TMPL_COMMENT:
                consume_tmpl_comment_block_(text_template_text, index, end);
                break;
            case Environment::CONTROL:
                control_block_success = consume_control_block_(text_template_text, index, end);
                if (!control_block_success) { index = text_length; }
                break;
        }
        index = end;
    }

    TokenizationResult result =
        control_block_success ? TokenizationResult() : TokenizationResult(current_line_, current_column_);

    current_line_ = 0;
    current_column_ = 0;

    return result;
}

void Lexer::consume_white_space_(const std::string& text, std::size_t begin, std::size_t& end) {
    std::size_t text_length = text.size();

    std::size_t index = begin;

    for (; index < text_length; ++index) {
        char character = text[index];
        if (!std::isspace(character)) {
            end = index;
            break;
        }
        if (character == NEWLINE_CHAR) {
            ++current_line_;
            current_column_ = 1;
        } else {
            ++current_column_;
        }
    }
}

void Lexer::consume_comment_line_(const std::string& text, std::size_t begin, std::size_t& end) {
    std::size_t text_length = text.size();

    if (text[begin] != MINUS_CHAR || text[begin + 1] != MINUS_CHAR) {
        end = begin;
        return;
    }

    std::size_t index = begin + 2;
    current_column_ += 2;

    for (; index < text_length; ++index) {
        if (text[index] == NEWLINE_CHAR) {
            break;
        }
        ++current_column_;
    }

    end = index;
}

TokenType Lexer::consume_special_operator_(const std::string& text, std::size_t begin, std::size_t& end) {
    std::size_t text_length = text.size();

    TokenType type = TokenType::UNDEFINED;

    end = begin + 1;

    switch (text[begin]) {
        case EQUALITY_MARK_CHAR:
            if (begin < text_length - 1 && text[begin + 1] == EQUALITY_MARK_CHAR) {
                ++end;
                type = TokenType::EQ_OP;
                break;
            }
            type = TokenType::ASSIGNMENT_OP;
            break;

        case PLUS_CHAR:
            type = TokenType::SUM_OP;
            break;

        case MINUS_CHAR:
            type = TokenType::SUBT_OP;
            break;

        case STAR_CHAR:
            type = TokenType::MULT_OP;
            break;
            
        case SLASH_CHAR:
            if (begin < text_length - 1 && text[begin + 1] == SLASH_CHAR) {
                ++end;
                type = TokenType::INT_DIV_OP;
            }
            type = TokenType::DIV_OP;
            break;

        case EXCLAMANTION_MARK_CHAR:
            if (begin < text_length - 1 && text[begin + 1] == EQUALITY_MARK_CHAR) {
                ++end;
                type = TokenType::NEQ_OP;
            }
            end = begin;
            break;

        case PERCENT_CHAR:
            type = TokenType::MODULO_OP;
            break;

        case TILDE_CHAR:
            type = TokenType::MATCH_OP;
            break;

        case LT_CHAR:
            if (begin < text_length - 1 && text[begin + 1] == EQUALITY_MARK_CHAR) {
                ++end;
                type = TokenType::LEQ_OP;
            }
            type = TokenType::LT_OP;
            break;

        case GT_CHAR:
            if (begin < text_length - 1 && text[begin + 1] == EQUALITY_MARK_CHAR) {
                ++end;
                type = TokenType::GEQ_OP;
            }
            type = TokenType::GT_OP;
            break;

        case HASH_CHAR:
            type = TokenType::LENGTH_OP;
            break;

        case PARENTHESIS_OPEN_CHAR:
            type = TokenType::PARENTH_OPEN;
            break;

        case PARENTHESIS_CLOSE_CHAR:
            type = TokenType::PARENTH_CLOSE;
            break;

        case BRACKET_OPEN_CHAR:
            type = TokenType::BRACKET_OPEN;
            break;

        case BRACKET_CLOSE_CHAR:
            type = TokenType::BRACKET_CLOSE;
            break;

        case BRACE_OPEN_CHAR:
            type = TokenType::BRACE_OPEN;
            break;

        case BRACE_CLOSE_CHAR:
            type = TokenType::BRACE_CLOSE;
            break;

        case COMMA_CHAR:
            type = TokenType::COMMA_DELIM;
            break;

        case COLON_CHAR:
            type = TokenType::COLON_DELIM;
            break;

        default:
            end = begin;
            break;
    }

    current_column_ += end - begin;

    return type;
}

TokenType Lexer::consume_number_(const std::string& text, std::size_t begin, std::size_t& end, number_result& result) {
    std::size_t text_length = text.size();

    bool is_int = true;
    bool is_negative = false;

    std::int64_t int_part = 0;

    if (text[begin] == MINUS_CHAR) {
        ++begin;
        is_negative = true;
    }

    for (std::size_t i = begin; i < text_length; ++i) {
        char digit = text[i];
        if (digit == UNDERSCORE_CHAR) { continue; }
        if (!std::isdigit(digit)) { 
            if (digit == DOT_CHAR) {
                is_int = false;
            }
            end = i;
            break;
        }
        ++current_column_;

        std::int64_t summand = digit - '0';
        if (is_negative) {
            summand = -summand;
        }
        int_part *= 10;
        if (!is_negative && int_part < 0) {
            end = i;
            return TokenType::UNDEFINED;
        }
        else if (is_negative && int_part > 0) {
            end = i;
            return TokenType::UNDEFINED;
        }
        int_part += summand;
    }

    if (end == begin) {
        return TokenType::UNDEFINED;
    }

    if (is_int) {
        result.int_value = int_part;
        return TokenType::INT_LIT;
    }

    std::double_t float_result = int_part;

    int order = 1;

    for (std::size_t i = end + 1; i < text_length; ++i) {
        char digit = text[i];
        if (digit == UNDERSCORE_CHAR) { 
            ++current_column_;
            continue; 
        }
        if (!std::isdigit(digit)) { 
            end = i;
            break;
        }
        ++current_column_;

        order *= 10;
        std::double_t summand = static_cast<std::double_t>(digit - '0') / order;
        if (is_negative) {
            summand = -summand;
        }
        float_result += summand;
    }

    if (end == begin) {
        return TokenType::UNDEFINED;
    }

    result.float_value = float_result;

    return TokenType::FLOAT_LIT;
}

TokenType Lexer::consume_string_(const std::string& text, std::size_t begin, std::size_t& end,
                                     std::string& result) {
    std::size_t text_length = text.size();

    if (!result.empty()) {
        result.clear();
    }

    if (text[begin] != QUOT_MARK_CHAR) {
        end = begin;
        return TokenType::UNDEFINED;
    }

    // line initial white space start column
    std::size_t liws_end_column = current_column_;
    bool liws = false;

    std::size_t index = begin + 1;

    for (; index < text_length; ++index) {
        char character = text[index];
        
        if (character == QUOT_MARK_CHAR) {
            ++current_column_;
            end = index + 1;
            break;
        }
        if (character == BACKSLASH_CHAR && text[index + 1] == QUOT_MARK_CHAR) {
            character = QUOT_MARK_CHAR;
            ++index;
            ++current_column_;
        }
        else if (character == NEWLINE_CHAR) {
            ++current_line_;
            current_column_ = 1;
            liws = true;
        } else {
            if (liws) {
                if (current_column_ >= liws_end_column || !std::isspace(character)) {
                    liws = false;
                } else if (std::isspace(character)) {
                    continue;
                }
            }
            ++current_column_;
        }

        result += character;
    }

    return TokenType::STRING_LIT;
}

TokenType Lexer::consume_identifier_(const std::string& text,
                                         std::size_t begin, std::size_t& end, std::string& name) {
    std::size_t text_length = text.size();

    if (!name.empty()) {
        name.clear();
    }

    for (std::size_t i = begin; i < text_length; ++i) {
        char character = text[i];
        
        if (!(std::isalpha(character) || std::isdigit(character) || character == UNDERSCORE_CHAR)) {
            end = i;
            break;
        }

        ++current_column_;

        name += character;
    }

    if (name.empty()) {
        return TokenType::UNDEFINED;
    }

    if (end == begin) {
        end = text_length;
    }

    return TokenType::IDENTIFIER;
}

TokenType Lexer::consume_keyword_(const std::string& text, std::size_t begin, std::size_t& end) {
    std::size_t text_length = text.size();

    std::size_t index = begin;

    for (; index < text_length; ++index) {
        if (std::isspace(text[index])) {
            break;
        }
    }

    end = index;

    if (end == begin) {
        return TokenType::UNDEFINED;
    }

    auto is_token = [&text, begin, end, this](const std::string& token_text) {
        bool eq = substr_eq(token_text, text, begin, end);
        if (eq) {
            current_column_ += end - begin;
        }
        return eq;
    };

    if (is_token(NOT_OP)) {
        return TokenType::NOT_OP;
    }
    if (is_token(AND_OP)) {
        return TokenType::AND_OP;
    }
    if (is_token(OR_OP)) {
        return TokenType::OR_OP;
    }
    if (is_token(IF)) {
        return TokenType::IF;
    }
    if (is_token(ELSE)) {
        return TokenType::ELSE;
    }
    if (is_token(FOR)) {
        return TokenType::FOR;
    }
    if (is_token(IN)) {
        return TokenType::IN;
    }
    if (is_token(END)) {
        return TokenType::END;
    }
    if (is_token(NIL)) {
        return TokenType::NIL;
    }

    end = begin;

    return TokenType::UNDEFINED;
}

TokenType Lexer::consume_control_block_end_(const std::string& text, std::size_t begin, std::size_t& end) {
    auto is_token = [&text, begin, &end, this](const std::string& token_text) {
        std::size_t supposive_end = begin + token_text.size();
        if (supposive_end > text.size()) {
            return false;
        }
        bool eq = substr_eq(token_text, text, begin, supposive_end);
        if (eq) {
            end = supposive_end;
            current_column_ += end - begin;
        }
        return eq;
    };

    if (is_token(template_directives_.block_end())) {
        return TokenType::BLOCK_CLOSE;
    }
    if (is_token(MINUS_CHAR + template_directives_.block_end())) {
        return TokenType::TRIM_BLOCK_CLOSE;
    }
    if (is_token(template_directives_.expression_end())) {
        return TokenType::EXPR_CLOSE;
    }
    if (is_token(MINUS_CHAR + template_directives_.expression_end())) {
        return TokenType::TRIM_EXPR_CLOSE;
    }

    end = begin;

    return TokenType::UNDEFINED;
}

bool Lexer::consume_control_block_(const std::string& text, std::size_t begin, std::size_t& end) {
    std::size_t text_length = text.size();

    TokenType type = TokenType::UNDEFINED;
    std::size_t line = current_line_;
    std::size_t column = current_column_;

    auto update_pos = [&line, &column, this]() {
        line = current_line_;
        column = current_column_;
    };

    number_result number;
    std::string str;

    std::size_t index = begin;

    consume_white_space_(text, index, end);
    update_pos();

    for (; index < text_length;) {
        consume_comment_line_(text, index, end);
        update_pos();
        index = end;

        type = consume_control_block_end_(text, index, end);
        if (type != TokenType::UNDEFINED) {
            token_list_.push_back(std::make_unique<Token>(type, line, column));
            environment_ = Environment::TEXT;
            break;
        }

        type = consume_keyword_(text, index, end);
        if (type != TokenType::UNDEFINED) {
            token_list_.push_back(std::make_unique<Token>(type, line, column));
            update_pos();
            if (end == text_length) {
                break;
            }
            index = end;
            consume_white_space_(text, index, end);
            update_pos();
            index = end;
            continue;
        }
        
        type = consume_special_operator_(text, index, end);
        if (type != TokenType::UNDEFINED) {
            token_list_.push_back(std::make_unique<Token>(type, line, column));
            update_pos();
            if (end == text_length) {
                break;
            }
            index = end;
        }

        type = consume_number_(text, index, end, number);
        if (type == TokenType::INT_LIT) {
            token_list_.push_back(std::make_unique<IntLitToken>(line, column, number.int_value));
            update_pos();
            if (end == text_length) {
                break;
            }
            index = end;
            continue;
        }
        if (type == TokenType::FLOAT_LIT) {
            token_list_.push_back(std::make_unique<FloatLitToken>(line, column, number.float_value));
            update_pos();
            if (end == text_length) {
                break;
            }
            index = end;
            continue;
        }

        type = consume_string_(text, index, end, str);
        if (type == TokenType::STRING_LIT) {
            token_list_.push_back(std::make_unique<TextContentToken>(type, line, column, std::move(str)));
            update_pos();
            if (end == text_length) {
                break;
            }
            index = end;
            continue;
        }

        type = consume_identifier_(text, index, end, str);
        if (type == TokenType::IDENTIFIER) {
            token_list_.push_back(std::make_unique<TextContentToken>(type, line, column, std::move(str)));
            update_pos();
            if (end == text_length) {
                break;
            }
            index = end;
            continue;
        }

        consume_white_space_(text, index, end);
        update_pos();

        // unrecognized character (or sequence of characters)
        if (type == TokenType::UNDEFINED && index == end) {
            return false;
        }

        index = end;
    }

    return true;
}

void Lexer::consume_tmpl_comment_block_(const std::string& text, std::size_t begin, std::size_t& end) {
    std::size_t text_length = text.size();

    auto is_token_at = [&text, &end, this](const std::string& token_text, std::size_t index) {
        std::size_t supposive_end = index + token_text.size();
        if (supposive_end > text.size()) {
            return false;
        }
        bool eq = substr_eq(token_text, text, index, supposive_end);
        if (eq) {
            end = supposive_end;
            current_column_ += end - index;
        }
        return eq;
    };

    std::size_t line = current_line_;
    std::size_t column = current_column_;

    std::size_t index = begin;

    for (; index < text_length; ++index) {
        line = current_line_;
        column = current_column_;
        if (text[index] == NEWLINE_CHAR) {
            ++current_line_;
            current_column_ = 1;
            continue;
        }
        if (text[index] == MINUS_CHAR && is_token_at(template_directives_.comment_end(), index + 1)) {
            token_list_.push_back(std::make_unique<Token>(TokenType::TRIM_TMPL_COMMENT_CLOSE, line, column));
            break;
        }
        if (is_token_at(template_directives_.comment_end(), index)) {
            token_list_.push_back(std::make_unique<Token>(TokenType::TMPL_COMMENT_CLOSE, line, column));
            break;
        }
        ++current_column_;
    }

    environment_ = Environment::TEXT;
}

void Lexer::consume_text_block_(const std::string& text, std::size_t begin, std::size_t& end) {
    std::size_t text_length = text.size();

    auto is_token_at = [&text, &end, this](const std::string& token_text, std::size_t index) {
        std::size_t supposive_end = index + token_text.size();
        if (supposive_end > text.size()) {
            return false;
        }
        bool eq = substr_eq(token_text, text, index, supposive_end);
        if (eq) {
            end = supposive_end;
            current_column_ += end - index;
        }
        return eq;
    };

    std::size_t text_line = current_line_;
    std::size_t text_column = current_column_;
    std::size_t line = current_line_;
    std::size_t column = current_column_;

    std::size_t index = begin;

    TokenType type = TokenType::UNDEFINED;

    for (; index < text_length; ++index) {
        line = current_line_;
        column = current_column_;
        if (text[index] == NEWLINE_CHAR) {
            ++current_line_;
            current_column_ = 1;
            continue;
        }
        if (text[index] == MINUS_CHAR && is_token_at(template_directives_.block_start(), index + 1)) {
            type = TokenType::TRIM_BLOCK_OPEN;
            break;
        }
        if (is_token_at(template_directives_.block_start(), index)) {
            type = TokenType::BLOCK_OPEN;
            break;
        }
        if (text[index] == MINUS_CHAR && is_token_at(template_directives_.expression_start(), index + 1)) {
            type = TokenType::TRIM_EXPR_OPEN;
            break;
        }
        if (is_token_at(template_directives_.expression_start(), index)) {
            type = TokenType::EXPR_OPEN;
            break;
        }
        if (text[index] == MINUS_CHAR && is_token_at(template_directives_.comment_start(), index + 1)) {
            type = TokenType::TRIM_TMPL_COMMENT_OPEN;
            break;
        }
        if (is_token_at(template_directives_.comment_start(), index)) {
            type = TokenType::TMPL_COMMENT_OPEN;
            break;
        }
        ++current_column_;
    }

    if (index != begin) {
        token_list_.push_back(std::make_unique<TextContentToken>(TokenType::TEXT,
                                                                 text_line, text_column,
                                                                 text.substr(begin, index - begin)));
    }

    if (type != TokenType::UNDEFINED) {
        token_list_.push_back(std::make_unique<Token>(type, line, column));
        switch (type) {
            case TokenType::TRIM_BLOCK_OPEN:
            case TokenType::BLOCK_OPEN:
            case TokenType::TRIM_EXPR_OPEN:
            case TokenType::EXPR_OPEN:
                environment_ = Environment::CONTROL;
                break;
            case TokenType::TRIM_TMPL_COMMENT_OPEN:
            case TokenType::TMPL_COMMENT_OPEN:
                environment_ = Environment::TMPL_COMMENT;
                break;
            default:
                break;
        }
    }
}

std::ostream& operator<<(std::ostream& stream, const Lexer& tokenizer) {
    for (auto&& token: tokenizer.token_list_) {
        stream << *token << std::endl;
    }
    return stream;
}
