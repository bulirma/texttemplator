#ifndef _TEXTTEMPLATOR_EXPR_NODE_H_
#define _TEXTTEMPLATOR_EXPR_NODE_H_

#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/variable/Variable.h"


class ExprNode: public Node {
    friend class AssignmentNode;

protected:
    bool m_is_silent;
    VarType m_inferred_type;

    inline void set_silent(bool silent = true) {
        m_is_silent = silent;
    }

public:
    ExprNode(logger_ptr_t logger, Position position):
        Node(logger, position), m_is_silent(false), m_inferred_type(VarType::UNDEFINED) {}

    virtual bool equal_tree(const Node& other) const override {
        if (type() != other.type()) { return false; }
        const ExprNode& o = dynamic_cast<const ExprNode&>(other);
        return m_position == o.m_position && 
            m_is_silent == o.m_is_silent && 
            m_inferred_type == o.m_inferred_type;
    }

    //virtual bool is_intifiable() const = 0;
    //virtual bool is_floatifiable() const = 0;
    //virtual bool is_boolifiable() const = 0;
    //virtual bool is_stringifiable() const = 0;
    
    virtual bool get_int([[maybe_unused]]i64_t& number) const {
        return false;
    }

    virtual bool get_float([[maybe_unused]]dbl_t& number) const {
        return false;
    }

    virtual bool get_bool([[maybe_unused]]bool& value) const {
        return false;
    }

    virtual bool get_str(str_t& text) const {
        bool available = false;
        switch (m_inferred_type) {
            case VarType::INT: {
                i64_t number;
                available = get_int(number);
                if (available) {
                    text = std::to_string(number);
                }
                break;
            }
            case VarType::FLOAT: {
                dbl_t number;
                available = get_float(number);
                if (available) {
                    text = std::to_string(number);
                }
                break;
            }
            case VarType::STRING:
                // TODO: throw logic error - should be overriden
            default:
                break;
        }
        return available;
    }

    virtual void infer_type() = 0;
    inline VarType inferred_type() const {
        return m_inferred_type;
    }

    VarType expr_type() const {
        return m_inferred_type;
    }

    void eval(str_t& output) override {
        str_t text;
        bool available = false;
        switch (m_inferred_type) {
            case VarType::INT: {
                i64_t number;
                available = get_int(number);
                if (available) {
                    text = std::to_string(number);
                }
                break;
            }
            case VarType::FLOAT: {
                dbl_t number;
                available = get_float(number);
                if (available) {
                    text = std::to_string(number);
                }
                break;
            }
            case VarType::STRING:
                available = get_str(text);
                break;
            default:
                break;
        }
        if (!available) {
            // TODO: error
        }
        output += text;
    }
};


#endif // !_TEXTTEMPLATOR_EXPR_NODE_H_
