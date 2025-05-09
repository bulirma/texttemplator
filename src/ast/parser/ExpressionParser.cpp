#include "texttemplator/ast/parser/ExpressionParser.h"

#include <cmath>
#include <limits>
#include <memory>
#include <new>
#include <stdexcept>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/Position.h"
#include "texttemplator/ast/node/AssignmentNode.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/BoolBinOpExprNode.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/ast/node/SumNode.h"
#include "texttemplator/ast/node/SubtNode.h"
#include "texttemplator/ast/node/MultNode.h"
#include "texttemplator/ast/node/DivNode.h"
#include "texttemplator/ast/node/IntDivNode.h"
#include "texttemplator/ast/node/ModNode.h"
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
#include "texttemplator/exception/MemoryException.h"
#include "texttemplator/exception/ParseException.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/variable/Variable.h"


ExpressionParser::ExpressionParser(const token_list_t& tokens, std::shared_ptr<Memory> memory, logger_ptr_t logger):
    m_tokens(tokens), m_memory(memory), m_logger(logger) {}


void ExpressionParser::create_literal_operand_node(operand_stack_t& operands,
                                                   const Token* token) {
    try {
        switch (token->type()) {
            case TokenType::INT_LIT: {
                const IntLitToken* lit_token = static_cast<const IntLitToken*>(token);
                operands.push(std::make_unique<IntNode>(m_logger, Position::from_token(*token), lit_token->value()));
                break;
            }
            case TokenType::FLOAT_LIT: {
                const FloatLitToken* lit_token = static_cast<const FloatLitToken*>(token);
                operands.push(std::make_unique<FloatNode>(m_logger, Position::from_token(*token), lit_token->value()));
                break;
            }
            case TokenType::FLOAT_NAN:
                operands.push(std::make_unique<FloatNode>(m_logger, Position::from_token(*token), std::nan("")));
                break;
            case TokenType::FLOAT_INF:
                operands.push(std::make_unique<FloatNode>(m_logger, Position::from_token(*token),
                                                          std::numeric_limits<dbl_t>::infinity()));
                break;
            case TokenType::BOOL_LIT: {
                const BoolLitToken* lit_token = static_cast<const BoolLitToken*>(token);
                operands.push(std::make_unique<BoolNode>(m_logger, Position::from_token(*token), lit_token->value()));
                break;
            }
            case TokenType::STRING_LIT: {
                const TextContentToken* lit_token = static_cast<const TextContentToken*>(token);
                operands.push(std::make_unique<StrNode>(m_logger, Position::from_token(*token), lit_token->text()));
                break;
            }
            default: /* TokenType::NIL */
                operands.push(std::make_unique<NilNode>(m_logger, Position::from_token(*token)));
                break;
        }
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(Position::from_token(*token), e.what());
    }
}

void ExpressionParser::check_variable_type(ExprNode* node) {
    if (node->type() == NodeType::VAR) {
        VarNode* varnode = dynamic_cast<VarNode*>(node);
        varnode->infer_type();
        if (varnode->inferred_type() == VarType::NIL) {
            throw ParseException::parsing_error_operator_does_not_accept_nil(node->position());
        }
        return;
    }
    if (node->type() == NodeType::INDEX) {
        IndexNode* indexnode = dynamic_cast<IndexNode*>(node);
        indexnode->infer_type();
        if (indexnode->inferred_type() == VarType::NIL) {
            throw ParseException::parsing_error_operator_does_not_accept_nil(node->position());
        }
        return;
    }
    if (node->type() == NodeType::NIL) {
        throw ParseException::parsing_error_operator_does_not_accept_nil(node->position());
    }
}

void ExpressionParser::create_operator_node(operand_stack_t& operands, BinOperator op, Position position) {
    std::unique_ptr<BinOpExprNode>&& operator_node = nullptr;
    try {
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
                operator_node = std::make_unique<BoolBinOpExprNode<NodeType::EQ>>(m_logger, position);
                break;
            case BinOperator::INEQUALITY:
                operator_node = std::make_unique<BoolBinOpExprNode<NodeType::NEQ>>(m_logger, position);
                break;
            case BinOperator::AND:
                operator_node = std::make_unique<BoolBinOpExprNode<NodeType::AND>>(m_logger, position);
                break;
            case BinOperator::OR:
                operator_node = std::make_unique<BoolBinOpExprNode<NodeType::OR>>(m_logger, position);
                break;
            case BinOperator::LT:
                operator_node = std::make_unique<BoolBinOpExprNode<NodeType::LT>>(m_logger, position);
                break;
            case BinOperator::GT:
                operator_node = std::make_unique<BoolBinOpExprNode<NodeType::GT>>(m_logger, position);
                break;
            case BinOperator::LEQ:
                operator_node = std::make_unique<BoolBinOpExprNode<NodeType::LEQ>>(m_logger, position);
                break;
            case BinOperator::GEQ:
                operator_node = std::make_unique<BoolBinOpExprNode<NodeType::GEQ>>(m_logger, position);
                break;
            case BinOperator::MATCH:
                operator_node = std::make_unique<BoolBinOpExprNode<NodeType::MATCH>>(m_logger, position);
                break;
            case BinOperator::NOT_MATCH:
                operator_node = std::make_unique<BoolBinOpExprNode<NodeType::NOT_MATCH>>(m_logger, position);
                break;
            case BinOperator::ASSIGNMENT:
                operator_node = std::make_unique<AssignmentNode>(m_logger, position, m_memory);
                break;
            default:
                // this should not happen
                throw std::logic_error("Invalid binary operator use");
                break;
        }
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(position, e.what());
    }
    if (operands.empty()) {
        throw ParseException::expression_parsing_error_missing_operand(position);
    }
    std::unique_ptr<ExprNode> right_node = std::move(operands.top());
    operands.pop();
    if (operands.empty()) {
        throw ParseException::expression_parsing_error_missing_operand(position);
    }
    std::unique_ptr<ExprNode> left_node = std::move(operands.top());
    operands.pop();
    operator_node->m_left = std::move(left_node);
    operator_node->m_right = std::move(right_node);
    if (op == BinOperator::ASSIGNMENT) {
        if (operator_node->m_left->type() != NodeType::VAR && 
            operator_node->m_left->type() != NodeType::INDEX) {
            throw ParseException::parsing_error_left_operand_unassignable(operator_node->position());
        }
        operator_node->infer_type();
    } else if (!accepts_nil(op)) {
        check_variable_type(operator_node->m_left.get());
        check_variable_type(operator_node->m_right.get());
    }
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
    Position allocation_position = Position::from_token(*(token_it->get()));
    try {
        while (token_it->get()->type() == TokenType::BRACKET_OPEN) {
            if (operands.empty()) {
                throw ParseException::expression_parsing_error_missing_operand(
                    Position::from_token(*(token_it->get())));
            }
            std::unique_ptr<ExprNode> source_node = std::move(operands.top());
            operands.pop();
            source_node->infer_type();
            const_token_list_it_t end = find_closest_token(m_tokens, token_it + 1, TokenType::BRACKET_CLOSE);
            if (end == m_tokens.end()) {
                throw ParseException::expression_parsing_error_missing_closing_bracket(allocation_position);
            }
            if (is_subscript_range(token_it + 1, end)) {
                // check if expression nodes (begin & end) are not null - otherwise substitute to boundaries
                // (end boundary is handled by NilNode)
                const_token_list_it_t delim = find_closest_token(m_tokens, token_it + 1, TokenType::COLON_DELIM);
                std::unique_ptr<ExprNode>&& begin_node = parse(token_it + 1, delim);
                if (begin_node == nullptr) {
                    begin_node = std::make_unique<IntNode>(m_logger, allocation_position, 0);
                }
                std::unique_ptr<ExprNode>&& end_node = parse(delim, end);
                if (end_node == nullptr) {
                    end_node = std::make_unique<NilNode>(m_logger, allocation_position);
                }
                begin_node->infer_type();
                end_node->infer_type();
                operands.push(std::make_unique<RangeNode>(m_logger, allocation_position,
                    std::move(source_node), std::move(begin_node), std::move(end_node)));
            } else {
                std::unique_ptr<ExprNode>&& index_node = parse(token_it + 1, end);
                if (index_node == nullptr) {
                    throw ParseException::expression_parsing_error_missing_subscript_operand(allocation_position);
                }
                index_node->infer_type();
                operands.push(std::make_unique<IndexNode>(m_logger, allocation_position, m_memory,
                    std::move(source_node), std::move(index_node)));
            }
            token_it = end + 1;
        }
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(allocation_position, e.what());
    }
    return token_it - 1;
}

// handles identifier which can either be
// direct variable or variable in associative array
// or substring range
// returns the iterator shift depending on operand variant
const_token_list_it_t ExpressionParser::handle_identifier(operand_stack_t& operands,
                                                          const_token_list_it_t token_it) {
    const TextContentToken* identifier_token = static_cast<const TextContentToken*>(token_it->get());
    Variable* var = m_memory->get_var(identifier_token->text());
    try {
        std::unique_ptr<VarNode>&& var_node =
            std::make_unique<VarNode>(m_logger, Position::from_token(*identifier_token), m_memory, var->id());
        operands.push(std::move(var_node));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(Position::from_token(*(token_it->get())), e.what());
    }
    if ((token_it + 1)->get()->type() != TokenType::BRACKET_OPEN) {
        return token_it;
    }
    return handle_subscript_operand(operands, token_it + 1);
}

const_token_list_it_t ExpressionParser::search_closing_parethesis(const_token_list_it_t token_it) {
    ts_t stack_count = 0;
    for (; token_it != m_tokens.end(); ++token_it) {
        if (token_it->get()->type() == TokenType::PARENTH_OPEN) {
            ++stack_count;
        } else if (token_it->get()->type() == TokenType::PARENTH_CLOSE) {
            if (stack_count == 0) { break; }
            ++stack_count;
        }
    }
    return token_it;
}

const_token_list_it_t ExpressionParser::handle_length_operator(operand_stack_t& operands,
                                                               const_token_list_it_t token_it) {
    const_token_list_it_t end;
    TokenType next_type = (token_it + 1)->get()->type();
    Position position = Position::from_token(*(token_it->get()));
    switch (next_type) {
        case TokenType::IDENTIFIER:
            end = handle_identifier(operands, token_it + 1);
            break;
        case TokenType::STRING_LIT:
            create_literal_operand_node(operands, (token_it + 1)->get());
            end = token_it + 2;
            break;
        case TokenType::PARENTH_OPEN: {
            end = search_closing_parethesis(token_it + 1);
            std::unique_ptr<ExprNode>&& operand_node = parse(token_it + 1, end);
            ++end;
            operands.push(std::move(operand_node));
            break;
        }
        default:
            throw ParseException::expression_parsing_error_invalid_length_operand(position);
    }
    if (operands.empty()) {
        throw ParseException::expression_parsing_error_missing_operand(position);
    }
    std::unique_ptr<ExprNode> operand_node = std::move(operands.top());
    operands.pop();
    try {
        operands.push(std::make_unique<LengthNode>(m_logger, position, std::move(operand_node)));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(position, e.what());
    }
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
        m_logger->debug("processing token {0} at {1}:{2}", TokenTypeRepr[static_cast<ts_t>(token->type())],
                        token->line(), token->start_column());
        //m_logger->trace("operators: {0}; positions: {1}", operators.size(), operator_positions.size());
        if (is_literal(token->type())) {
            create_literal_operand_node(operands, token);
        } else if (token->type() == TokenType::IDENTIFIER) {
            it = handle_identifier(operands, it);
        } else if (token->type() == TokenType::LENGTH_OP) {
            it = handle_length_operator(operands, it);
        } else if (token->type() == TokenType::PARENTH_OPEN) {
            operators.push(BinOperator::OPEN_PARENTHESIS);
            operator_positions.push(Position::from_token(*token));
        } else if (token->type() == TokenType::PARENTH_CLOSE) {
            while (!operators.empty() && is_operation_operator(operators.top())) {
                create_operator_node(operands, operators.top(), operator_positions.top());
                operators.pop();
                operator_positions.pop();
            }

            // remove the opening parenthesis
            if (operators.empty() || operators.top() != BinOperator::OPEN_PARENTHESIS) {
                throw ParseException::expression_parsing_error_missing_operand(Position::from_token(*token));
            }
            operators.pop();
            operator_positions.pop();
        } else if (is_operator(token->type())) {
            //m_logger->trace("operator detected");
            BinOperator current_op = translate_operator(token->type());
            BinOperator stack_op = BinOperator::UNDEFINED;
            while (!operators.empty() && is_operation_operator(operators.top())) {
                stack_op = operators.top();
                //m_logger->trace("stack operator: {0}; detected operator: {1}",
                //                static_cast<ts_t>(stack_op), static_cast<ts_t>(current_op));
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
            throw ParseException::expression_parsing_error_invalid_expression_token(
                Position::from_token(*token));
        }
    }

    BinOperator op = BinOperator::UNDEFINED;
    while (!operators.empty()) {
        op = operators.top();
        operators.pop();
        if (!is_operation_operator(op)) {
            throw ParseException::expression_parsing_error_unmatched_opening_parethesis(operator_positions.top());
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
        throw ParseException::expression_parsing_error_unused_operands(operands.top().get()->position());
    }

    if (root_node->inferred_type() == VarType::UNDEFINED) {
        root_node->infer_type();
    }

    return root_node;
}
