#include "texttemplator/ast/parser/ExpressionParser.h"

#include <memory>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/SumNode.h"
#include "texttemplator/ast/node/SubtNode.h"
#include "texttemplator/ast/node/MultNode.h"
#include "texttemplator/ast/node/DivNode.h"
#include "texttemplator/ast/node/IntDivNode.h"
#include "texttemplator/ast/node/ModNode.h"
#include "texttemplator/ast/node/EqualNode.h"
#include "texttemplator/ast/node/NotEqualNode.h"
#include "texttemplator/ast/node/LessThanNode.h"
#include "texttemplator/ast/node/GreaterThanNode.h"
#include "texttemplator/ast/node/LessEqualNode.h"
#include "texttemplator/ast/node/GreaterEqualNode.h"
#include "texttemplator/ast/node/MatchNode.h"
#include "texttemplator/ast/node/NotMatchNode.h"
#include "texttemplator/ast/node/AndNode.h"
#include "texttemplator/ast/node/OrNode.h"
#include "texttemplator/ast/node/VarNode.h"
#include "texttemplator/ast/node/IndexNode.h"
#include "texttemplator/ast/node/RangeNode.h"
#include "texttemplator/ast/node/LengthNode.h"
#include "texttemplator/ast/node/IntNode.h"
#include "texttemplator/ast/node/FloatNode.h"
#include "texttemplator/ast/node/BoolNode.h"
#include "texttemplator/ast/node/StrNode.h"
#include "texttemplator/ast/node/NilNode.h"
#include "texttemplator/ast/parser/Operator.h"
#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


ExpressionParser::ExpressionParser(const token_list_t& tokens, AssocArrVariable& memory):
    m_tokens(tokens), m_memory(memory) {}


void ExpressionParser::create_literal_operand_node(std::stack<std::unique_ptr<ExprNode>>& operands,
                                                   const Token* token) {
    if (token->type() == TokenType::INT_LIT) {
        const IntLitToken* lit_token = static_cast<const IntLitToken*>(token);
        operands.push(std::make_unique<IntNode>(lit_token->value()));
    } else if (token->type() == TokenType::FLOAT_LIT) {
        const FloatLitToken* lit_token = static_cast<const FloatLitToken*>(token);
        operands.push(std::make_unique<FloatNode>(lit_token->value()));
    } else if (token->type() == TokenType::BOOL_LIT) {
        const BoolLitToken* lit_token = static_cast<const BoolLitToken*>(token);
        operands.push(std::make_unique<BoolNode>(lit_token->value()));
    } else if (token->type() == TokenType::STRING_LIT) {
        const TextContentToken* lit_token = static_cast<const TextContentToken*>(token);
        operands.push(std::make_unique<StrNode>(lit_token->text()));
    } else /*if (token->type() == TokenType::NIL)*/ {
        operands.push(std::make_unique<NilNode>());
    }
}

void ExpressionParser::create_operator_node(std::stack<std::unique_ptr<ExprNode>>& operands,
                                            const Token* token) {
    std::unique_ptr<BinOpExprNode>&& operator_node = nullptr;
    switch (token->type()) {
        case TokenType::SUM_OP:
            operator_node = std::make_unique<SumNode>();
            break;
        case TokenType::SUBT_OP:
            operator_node = std::make_unique<SubtNode>();
            break;
        case TokenType::MULT_OP:
            operator_node = std::make_unique<MultNode>();
            break;
        case TokenType::DIV_OP:
            operator_node = std::make_unique<DivNode>();
            break;
        case TokenType::INT_DIV_OP:
            operator_node = std::make_unique<IntDivNode>();
            break;
        case TokenType::MODULO_OP:
            operator_node = std::make_unique<ModNode>();
            break;
        case TokenType::EQ_OP:
            operator_node = std::make_unique<EqualNode>();
            break;
        case TokenType::NEQ_OP:
            operator_node = std::make_unique<NotEqualNode>();
            break;
        case TokenType::AND_OP:
            operator_node = std::make_unique<AndNode>();
            break;
        case TokenType::OR_OP:
            operator_node = std::make_unique<OrNode>();
            break;
        case TokenType::LT_OP:
            operator_node = std::make_unique<LessThanNode>();
            break;
        case TokenType::GT_OP:
            operator_node = std::make_unique<GreaterThanNode>();
            break;
        case TokenType::LEQ_OP:
            operator_node = std::make_unique<LessEqualNode>();
            break;
        case TokenType::GEQ_OP:
            operator_node = std::make_unique<GreaterEqualNode>();
            break;
        case TokenType::MATCH_OP:
            operator_node = std::make_unique<MatchNode>();
            break;
        case TokenType::NOT_MATCH_OP:
            operator_node = std::make_unique<NotMatchNode>();
            break;
    }
}

// token range has to contain colon delimiter
// used when we have range of tokens within subscript operator to distinguish index from range
bool ExpressionParser::is_subscript_range(const_token_list_it_t begin, const_token_list_it_t end) {
    for (auto it = begin; it != end; ++it) {
        if (it->get()->type() == TokenType::COLON_DELIM) {
            return true;
        }
    }
    return false;
}

// handles subscript operator(s) encountered after identifier
// returns the iterator shift depending on operand variant
const_token_list_it_t ExpressionParser::handle_subscript_operand(std::stack<std::unique_ptr<ExprNode>>& operands,
                                                                 const_token_list_it_t token_it) {
    const_token_list_it_t begin = token_it;
    while (begin->get()->type() != TokenType::BRACE_OPEN) {
        std::unique_ptr<ExprNode> source_node = std::move(operands.top());
        operands.pop();
        const_token_list_it_t end = Parser::find_block_end(m_tokens, (token_it + 2), TokenType::BRACE_CLOSE);
        if (end == m_tokens.end()) {
            // TODO: handle not found subscription closing brace
        }
        if (is_subscript_range((token_it + 2), end)) {
            // TODO: check if expression nodes (begin & end) are not null (otherwise substitute)
            const_token_list_it_t delim = Parser::find_block_end(m_tokens, (token_it + 2), TokenType::BRACE_CLOSE);
            std::unique_ptr<ExprNode>&& begin_node = parse(begin, delim);
            std::unique_ptr<ExprNode>&& end_node = parse(delim, end);
            operands.push(std::make_unique<RangeNode>(
                std::move(source_node), std::move(begin_node), std::move(end_node)));
        } else {
            // TODO: check if index_node is not null (otherwise error)
            std::unique_ptr<ExprNode>&& index_node = parse(begin, end);
            operands.push(std::make_unique<IndexNode>(
                std::move(source_node), std::move(index_node)));
        }
        begin = end + 1;
    }
    return begin - 1;
}

// handles identifier which can either be
// direct variable or variable in associative array
// or substring range
// returns the iterator shift depending on operand variant
const_token_list_it_t ExpressionParser::handle_identifier(std::stack<std::unique_ptr<ExprNode>>& operands,
                                                          const_token_list_it_t token_it) {
    const TextContentToken* identifier_token = static_cast<const TextContentToken*>(token_it->get());
    Variable* var = m_memory.get_var(identifier_token->text());
    std::unique_ptr<VarNode>&& var_node = std::make_unique<VarNode>(var);
    operands.push(std::move(var_node));
    if ((token_it + 1)->get()->type() != TokenType::BRACE_OPEN) {
        return token_it;
    }
    return handle_subscript_operand(operands, (token_it + 1));
}

// TODO: not correct, search expression for different token types
const_token_list_it_t ExpressionParser::handle_length_operator(std::stack<std::unique_ptr<ExprNode>>& operands,
                                                               const_token_list_it_t token_it) {
    if ((token_it + 1)->get()->type() != TokenType::IDENTIFIER) {
        // TODO: handle invalid length operator use
    }
    auto end = handle_identifier(operands, (token_it + 1));
    std::unique_ptr<ExprNode> operand_node = std::move(operands.top());
    operands.pop();
    operands.push(std::make_unique<LengthNode>(std::move(operand_node)));
    return end;
}

std::unique_ptr<ExprNode> ExpressionParser::parse(const_token_list_it_t begin, const_token_list_it_t end) {
    if (begin == end) {
        return nullptr;
    }
    std::stack<std::unique_ptr<ExprNode>> operands;
    std::stack<Operator> operators;
    for (auto it = begin; it != end; ++it) {
        const Token* token = it->get();
        if (is_literal(token->type())) {
            create_literal_operand_node(operands, token);
        } else if (token->type() == TokenType::IDENTIFIER) {
            it = handle_identifier(operands, it);
        } else if (token->type() == TokenType::LENGTH_OP) {
            it = handle_length_operator(operands, it);
        } else if (token->type() == TokenType::PARENTH_OPEN) {
            operators.push(Operator::OPEN_PARENTHESIS);
        } else if (token->type() == TokenType::PARENTH_CLOSE) {
        } else if (is_operator(token->type())) {
        }
    }
    return nullptr;
}
