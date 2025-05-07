#ifndef _TEXTTEMPLATOR_TEXT_NODE_H_
#define _TEXTTEMPLATOR_TEXT_NODE_H_


#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"


class TextNode: public Node {
private:
    std::string m_text;

public:
    TextNode(logger_ptr_t logger, Position position, const str_t& text);

    virtual bool equal_tree(const Node& other) const override;

    void trim_left();
    void trim_right();
    
    NodeType type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;

    void eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_TEXT_NODE_H_
