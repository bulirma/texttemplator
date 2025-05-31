#ifndef _TEXTTEMPLATOR_BOOL_BIN_OP_EXPR_NODE_H_
#define _TEXTTEMPLATOR_BOOL_BIN_OP_EXPR_NODE_H_


#include <regex>

#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/IndexNode.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/variable/Variable.h"


template<NodeType T>
class BoolBinOpExprNode: public BinOpExprNode {
    static_assert(is_bool_bin_op_type(T));
public:
    BoolBinOpExprNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

    BoolBinOpExprNode(logger_ptr_t logger,
                      Position position,
                      std::unique_ptr<ExprNode>&& left,
                      std::unique_ptr<ExprNode>&& right):
        BinOpExprNode(logger, position, std::move(left), std::move(right)) {}
    
    bool get_bool(bool& value) const override {
        if (m_left->type() == NodeType::INDEX) {
            dynamic_cast<IndexNode*>(m_left.get())->init();
        }
        if (m_right->type() == NodeType::INDEX) {
            dynamic_cast<IndexNode*>(m_right.get())->init();
        }
        VarType left_type = m_left->value_type();
        VarType right_type = m_right->value_type();
        if (left_type == VarType::NIL || right_type == VarType::NIL) {
            switch (T) {
                case NodeType::EQ:
                    value = left_type == right_type;
                    return true;
                case NodeType::NEQ:
                    value = left_type != right_type;
                    return true;
                default:
                    return false;
            }
        }
        if (left_type == VarType::BOOL) {
            bool lb, rb;
            bool la = m_left->get_bool(lb);
            bool ra = m_right->get_bool(rb);
            if (la && ra) {
                switch (T) {
                    case NodeType::EQ:
                        value = lb == rb;
                        break;
                    case NodeType::NEQ:
                        value = lb != rb;
                        break;
                    case NodeType::AND:
                        value = lb && rb;
                        break;
                    case NodeType::OR:
                        value = lb || rb;
                        break;
                    default:
                        // suppress the warning
                        break;
                }
                return true;
            }
            return false;
        }
        if (left_type == VarType::STRING) {
            str_t ls, rs;
            bool la = m_left->get_str(ls);
            bool ra = m_right->get_str(rs);
            if (la && ra) {
                switch (T) {
                    case NodeType::EQ:
                        value = ls == rs;
                        break;
                    case NodeType::NEQ:
                        value = ls != rs;
                        break;
                    case NodeType::LT:
                        value = ls < rs;
                        break;
                    case NodeType::LEQ:
                        value = ls <= rs;
                        break;
                    case NodeType::GT:
                        value = ls > rs;
                        break;
                    case NodeType::GEQ:
                        value = ls >= rs;
                        break;
                    case NodeType::MATCH:
                    case NodeType::NOT_MATCH: {
                        std::regex pattern(rs);
                        value = std::regex_search(ls, pattern);
                        if (T == NodeType::NOT_MATCH) {
                            value = !value;
                        }
                        break;
                    }
                    default:
                        // suppress the warning
                        break;
                }
                return true;
            }
            return false;
        }
        if (left_type == VarType::INT && right_type == VarType::INT) {
            i64_t li, ri;
            bool la = m_left->get_int(li);
            bool ra = m_right->get_int(ri);
            if (la && ra) {
                switch (T) {
                    case NodeType::EQ:
                        value = li == ri;
                        break;
                    case NodeType::NEQ:
                        value = li != ri;
                        break;
                    case NodeType::LT:
                        value = li < ri;
                        break;
                    case NodeType::LEQ:
                        value = li <= ri;
                        break;
                    case NodeType::GT:
                        value = li > ri;
                        break;
                    case NodeType::GEQ:
                        value = li >= ri;
                        break;
                    default:
                        // suppress the warning
                        break;
                }
                return true;
            }
            return false;
        }
        dbl_t lf, rf;
        bool la = m_left->get_float(lf);
        bool ra = m_right->get_float(rf);
        if (la && ra) {
            switch (T) {
                case NodeType::EQ:
                case NodeType::NEQ:
                    value = fabs(lf - rf) < std::numeric_limits<dbl_t>::epsilon();
                    if (T == NodeType::NEQ) {
                        value = !value;
                    }
                    break;
                case NodeType::LT:
                    value = lf < rf;
                    break;
                case NodeType::LEQ:
                    value = lf < rf && fabs(lf - rf) < std::numeric_limits<dbl_t>::epsilon();
                    break;
                case NodeType::GT:
                    value = lf > rf;
                    break;
                case NodeType::GEQ:
                    value = lf > rf && fabs(lf - rf) < std::numeric_limits<dbl_t>::epsilon();
                    break;
                default:
                    // suppress the warning
                    break;
            }
            return true;
        }
        return false;
    }

    VarType value_type() const override {
        VarType left_type = m_left->value_type();
        VarType right_type = m_right->value_type();
        switch (T) {
            case NodeType::EQ:
            case NodeType::NEQ: {
                if (left_type == right_type) {
                    return VarType::BOOL;
                }
                if (left_type == VarType::INT && right_type == VarType::FLOAT) {
                    return VarType::BOOL;
                }
                if (left_type == VarType::FLOAT && right_type == VarType::INT) {
                    return VarType::BOOL;
                }
                break;
            }
            case NodeType::LT:
            case NodeType::LEQ:
            case NodeType::GT:
            case NodeType::GEQ: {
                if (left_type == VarType::STRING && right_type == VarType::STRING) {
                    return VarType::BOOL;
                }
                if (left_type == VarType::INT || left_type == VarType::FLOAT) {
                    if (right_type == VarType::INT || right_type == VarType::FLOAT) {
                        return VarType::BOOL;
                    }
                }
                break;
            }
            case NodeType::MATCH:
            case NodeType::NOT_MATCH: {
                if (left_type == VarType::STRING && right_type == VarType::STRING) {
                    return VarType::BOOL;
                }
                break;
            }
            case NodeType::AND:
            case NodeType::OR: {
                if (left_type == VarType::BOOL && right_type == VarType::BOOL) {
                    return VarType::BOOL;
                }
                break;
            }
            default:
                // suppress the warning
                break;
        }
        throw RuntimeException::type_error_invalid_expression(m_position);
    }

    NodeType type() const override {
        return T;
    }
};


#endif // !_TEXTTEMPLATOR_BOOL_BIN_OP_EXPR_NODE_H_
