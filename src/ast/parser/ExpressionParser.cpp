#include "texttemplator/ast/parser/ExpressionParser.h"

#include <cmath>
#include <limits>
#include <memory>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/Position.h"
#include "texttemplator/ast/node/AssignmentNode.h"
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
#include "texttemplator/ast/parser/ParseUtil.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


ExpressionParser::ExpressionParser(const token_list_t& tokens, AssocArrVariable& memory, logger_ptr_t logger):
    m_tokens(tokens), m_memory(memory), m_logger(logger) {}


void ExpressionParser::create_literal_operand_node(operand_stack_t& operands,
                                                   const Token* token) {
    switch (token->type()) {
        case TokenType::INT_LIT: {
            const IntLitToken* lit_token = static_cast<const IntLitToken*>(token);
            operands.push(std::make_unique<IntNode>(m_logger, Position::from_token(*token) ,lit_token->value()));
            break;
        }
        case TokenType::FLOAT_LIT: {
            const FloatLitToken* lit_token = static_cast<const FloatLitToken*>(token);
            operands.push(std::make_unique<FloatNode>(m_logger, Position::from_token(*token) ,lit_token->value()));
            break;
        }
        case TokenType::FLOAT_NAN:
            operands.push(std::make_unique<FloatNode>(m_logger, Position::from_token(*token) ,std::nan("")));
            break;
        case TokenType::FLOAT_INF:
            operands.push(std::make_unique<FloatNode>(m_logger, Position::from_token(*token) ,std::numeric_limits<dbl_t>::infinity()));
            break;
        case TokenType::BOOL_LIT: {
            const BoolLitToken* lit_token = static_cast<const BoolLitToken*>(token);
            operands.push(std::make_unique<BoolNode>(m_logger, Position::from_token(*token) ,lit_token->value()));
            break;
        }
        case TokenType::STRING_LIT: {
            const TextContentToken* lit_token = static_cast<const TextContentToken*>(token);
            operands.push(std::make_unique<StrNode>(m_logger, Position::from_token(*token) ,lit_token->text()));
            break;
        }
        default: /* TokenType::NIL */
            operands.push(std::make_unique<NilNode>(m_logger, Position::from_token(*token)));
            break;
    }
}

void ExpressionParser::create_operator_node(operand_stack_t& operands, BinOperator op, Position position) {
    // TODO: handle dynamic allocation
    std::unique_ptr<BinOpExprNode>&& operator_node = nullptr;
    switch (op) {
        case BinOperator::SUM:
            operator_node = std::make_unique<SumNode>(m_logger, position);
            break;
        case BinOperator::SUBTRACTION:
            operator_node = std::make_unique<SubtNode>(m_logger, position);
            break;
        case BinOperator::MULTIPLICATION:
            operator_node = std::make_unique<MultNode>(m_logger, position);
            break;
        case BinOperator::DIVISION:
            operator_node = std::make_unique<DivNode>(m_logger, position);
            break;
        case BinOperator::INT_DIVISION:
            operator_node = std::make_unique<IntDivNode>(m_logger, position);
            break;
        case BinOperator::MODULO:
            operator_node = std::make_unique<ModNode>(m_logger, position);
            break;
        case BinOperator::EQUALITY:
            operator_node = std::make_unique<EqualNode>(m_logger, position);
            break;
        case BinOperator::INEQUALITY:
            operator_node = std::make_unique<NotEqualNode>(m_logger, position);
            break;
        case BinOperator::AND:
            operator_node = std::make_unique<AndNode>(m_logger, position);
            break;
        case BinOperator::OR:
            operator_node = std::make_unique<OrNode>(m_logger, position);
            break;
        case BinOperator::LT:
            operator_node = std::make_unique<LessThanNode>(m_logger, position);
            break;
        case BinOperator::GT:
            operator_node = std::make_unique<GreaterThanNode>(m_logger, position);
            break;
        case BinOperator::LEQ:
            operator_node = std::make_unique<LessEqualNode>(m_logger, position);
            break;
        case BinOperator::GEQ:
            operator_node = std::make_unique<GreaterEqualNode>(m_logger, position);
            break;
        case BinOperator::MATCH:
            operator_node = std::make_unique<MatchNode>(m_logger, position);
            break;
        case BinOperator::NOT_MATCH:
            operator_node = std::make_unique<NotMatchNode>(m_logger, position);
            break;
        case BinOperator::ASSIGNMENT:
            // TODO: implement
            operator_node = std::make_unique<AssignmentNode>(m_logger, position, m_memory);
            break;
        default:
            // TODO: error
            break;
    }
    if (operands.empty()) {
        // TODO: handle empty operands error
    }
    std::unique_ptr<ExprNode> right_node = std::move(operands.top());
    operands.pop();
    if (operands.empty()) {
        // TODO: handle empty operands error
    }
    std::unique_ptr<ExprNode> left_node = std::move(operands.top());
    operands.pop();
    operator_node->m_left = std::move(left_node);
    operator_node->m_right = std::move(right_node);
    operands.push(std::move(operator_node));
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
const_token_list_it_t ExpressionParser::handle_subscript_operand(operand_stack_t& operands,
                                                                 const_token_list_it_t token_it) {
    const_token_list_it_t begin = token_it;
    while (begin->get()->type() != TokenType::BRACKET_OPEN) {
        if (operands.empty()) {
            // TODO: handle empty operands error
        }
        std::unique_ptr<ExprNode> source_node = std::move(operands.top());
        operands.pop();
        const_token_list_it_t end = find_closest_token(m_tokens, token_it + 2, TokenType::BRACKET_CLOSE);
        if (end == m_tokens.end()) {
            // TODO: handle not found subscription closing brace
        }
        if (is_subscript_range(token_it + 2, end)) {
            // TODO: check if expression nodes (begin & end) are not null (otherwise substitute)
            const_token_list_it_t delim = find_closest_token(m_tokens, token_it + 2, TokenType::COLON_DELIM);
            std::unique_ptr<ExprNode>&& begin_node = parse(begin, delim);
            std::unique_ptr<ExprNode>&& end_node = parse(delim, end);
            operands.push(std::make_unique<RangeNode>(m_logger, Position::from_token(*(begin->get())),
                std::move(source_node), std::move(begin_node), std::move(end_node)));
        } else {
            // TODO: check if index_node is not null (otherwise error)
            std::unique_ptr<ExprNode>&& index_node = parse(begin, end);
            operands.push(std::make_unique<IndexNode>(m_logger, Position::from_token(*(begin->get())),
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
const_token_list_it_t ExpressionParser::handle_identifier(operand_stack_t& operands,
                                                          const_token_list_it_t token_it) {
    const TextContentToken* identifier_token = static_cast<const TextContentToken*>(token_it->get());
    Variable* var = m_memory.get_var(identifier_token->text());
    std::unique_ptr<VarNode>&& var_node =
        std::make_unique<VarNode>(m_logger, Position::from_token(*identifier_token), var);
    operands.push(std::move(var_node));
    if ((token_it + 1)->get()->type() != TokenType::BRACKET_OPEN) {
        return token_it;
    }
    return handle_subscript_operand(operands, token_it + 1);
}

// TODO: not correct, search expression for different token types
const_token_list_it_t ExpressionParser::handle_length_operator(operand_stack_t& operands,
                                                               const_token_list_it_t token_it) {
    if ((token_it + 1)->get()->type() != TokenType::IDENTIFIER) {
        // TODO: handle invalid length operator use
    }
    auto end = handle_identifier(operands, token_it + 1);
    if (operands.empty()) {
        // TODO: handle empty operands error
    }
    std::unique_ptr<ExprNode> operand_node = std::move(operands.top());
    operands.pop();
    operands.push(std::make_unique<LengthNode>(
        m_logger, Position::from_token(*(token_it->get())), std::move(operand_node)));
    return end;
}

std::unique_ptr<ExprNode> ExpressionParser::parse(const_token_list_it_t begin, const_token_list_it_t end) {
    if (begin == end) {
        return nullptr;
    }
    operand_stack_t operands;
    std::stack<BinOperator> operators;
    std::stack<Position> operator_positions;
    for (auto it = begin; it != end; ++it) {
        const Token* token = it->get();
        if (is_literal(token->type())) {
            create_literal_operand_node(operands, token);
        } else if (token->type() == TokenType::IDENTIFIER) {
            it = handle_identifier(operands, it);
        } else if (token->type() == TokenType::LENGTH_OP) {
            it = handle_length_operator(operands, it);
        } else if (token->type() == TokenType::PARENTH_OPEN) {
            operators.push(BinOperator::OPEN_PARENTHESIS);
        } else if (token->type() == TokenType::PARENTH_CLOSE) {
            BinOperator op = BinOperator::UNDEFINED;
            while (!operators.empty() && is_operation_operator(operators.top())) {
                op = operators.top();
                operators.pop();
                create_operator_node(operands, op, operator_positions.top());
                operator_positions.pop();
            }

            //remove the opening parenthesis
            if (operators.empty() || operators.top() != BinOperator::OPEN_PARENTHESIS) {
                // TODO: handle missing opening parethesis
            }
            operators.pop();
            operator_positions.pop();
        } else if (is_operator(token->type())) {
            BinOperator current_op = translate_operator(token->type());
            BinOperator stack_op = BinOperator::UNDEFINED;
            while (!operators.empty() && is_operation_operator(operators.top())) {
                stack_op = operators.top();
                if (!right_lower_piority(stack_op, current_op)) {
                    break;
                }
                operators.pop();
                create_operator_node(operands, current_op, operator_positions.top());
                operator_positions.pop();
            }
            operators.push(current_op);
            operator_positions.push(Position::from_token(*token));
        } else {
            // TODO: handle syntax error (invalid expression token)
        }

        BinOperator op = BinOperator::UNDEFINED;
        while (!operators.empty()) {
            op = operators.top();
            operators.pop();
            if (!is_operation_operator(op)) {
                // TODO: handle unmatched opening parenthesis error
            }
            create_operator_node(operands, op, operator_positions.top());
            operator_positions.pop();
        }

        // empty expression - should not happen
        //
        //if (operands.empty()) {
        //    return nullptr;
        //}

        std::unique_ptr<ExprNode> root_node = std::move(operands.top());
        operands.pop();
        if (!operands.empty()) {
            // TODO: handle unused operands
        }

        return root_node;
    }
    return nullptr;
}
