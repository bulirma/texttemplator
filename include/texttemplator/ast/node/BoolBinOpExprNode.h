#ifndef _TEXTTEMPLATOR_BOOL_BIN_OP_EXPR_NODE_H_
#define _TEXTTEMPLATOR_BOOL_BIN_OP_EXPR_NODE_H_


#include <regex>

#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/lexer/TokenTextRepr.h"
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
        if (m_inferred_type == VarType::UNDEFINED) { return false; }
        if (m_left->inferred_type() == VarType::BOOL) {
            bool lb, rb;
            bool la = m_left->get_bool(lb);
            bool ra = m_left->get_bool(rb);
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
        if (m_left->inferred_type() == VarType::STRING) {
            str_t ls, rs;
            bool la = m_left->get_str(ls);
            bool ra = m_left->get_str(rs);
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
        if (m_left->inferred_type() == VarType::INT && m_right->inferred_type() == VarType::INT) {
            i64_t li, ri;
            bool la = m_left->get_int(li);
            bool ra = m_left->get_int(ri);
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
        bool ra = m_left->get_float(rf);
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

    void infer_type() override {
        VarType left_type = m_left->inferred_type();
        VarType right_type = m_right->inferred_type();
        switch (T) {
            case NodeType::EQ:
            case NodeType::NEQ: {
                if (left_type == right_type) {
                    m_inferred_type = VarType::BOOL;
                    return;
                }
                if (left_type == VarType::INT && right_type == VarType::FLOAT) {
                    m_inferred_type = VarType::BOOL;
                    return;
                }
                if (left_type == VarType::FLOAT && right_type == VarType::INT) {
                    m_inferred_type = VarType::BOOL;
                }
                break;
            }
            case NodeType::LT:
            case NodeType::LEQ:
            case NodeType::GT:
            case NodeType::GEQ: {
                if (left_type == VarType::STRING && right_type == VarType::STRING) {
                    m_inferred_type = VarType::BOOL;
                    return;
                }
                if (left_type == VarType::INT || left_type == VarType::FLOAT) {
                    if (right_type == VarType::INT || right_type == VarType::FLOAT) {
                        m_inferred_type = VarType::BOOL;
                    }
                }
                break;
            }
            case NodeType::MATCH:
            case NodeType::NOT_MATCH: {
                if (left_type == VarType::STRING && right_type == VarType::STRING) {
                    m_inferred_type = VarType::BOOL;
                }
                break;
            }
            case NodeType::AND:
            case NodeType::OR: {
                if (left_type == VarType::BOOL && right_type == VarType::BOOL) {
                    m_inferred_type = VarType::BOOL;
                }
                break;
            }
            default:
                // suppress the warning
                break;
        }
    }

    NodeType type() const override {
        return T;
    }
};


#endif // !_TEXTTEMPLATOR_BOOL_BIN_OP_EXPR_NODE_H_
