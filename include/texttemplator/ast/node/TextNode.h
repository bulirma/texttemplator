#ifndef _TEXTTEMPLATOR_TEXT_NODE_H_
#define _TEXTTEMPLATOR_TEXT_NODE_H_


#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"


class TextNode: public Node {
private:
    std::string m_text;

public:
    TextNode(const str_t& text);

    void trim_left();
    void trim_right();
    
    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_TEXT_NODE_H_
