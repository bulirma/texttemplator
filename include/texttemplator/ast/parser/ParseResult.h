#ifndef _TEXTTEMPLATOR_PARSE_RESULT_H_
#define _TEXTTEMPLATOR_PARSE_RESULT_H_


#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ContainerNode.h"


enum class YieldResultMeansType { NORMAL, END, ELSE };

struct ParseContainerResult {
public:
    const_token_list_it_t m_it;
    YieldResultMeansType m_means;
    bool m_block_continue;
    ContainerNode* m_last_subnode;

    ParseContainerResult(const_token_list_it_t it);

    ParseContainerResult(const_token_list_it_t it,
                         YieldResultMeansType means,
                         bool block_continue,
                         ContainerNode* last_subnode);
};

struct ControlDirectiveParserResult {
public:
    const_token_list_it_t m_it;
    YieldResultMeansType m_means;
    bool m_is_block_end;
    bool m_trim_next_text_node_left;
    ContainerNode* m_last_subnode;

    ControlDirectiveParserResult(const_token_list_it_t it);

    ControlDirectiveParserResult(const_token_list_it_t it,
                                 YieldResultMeansType means,
                                 bool is_block_end,
                                 bool trim_next_text_node_left,
                                 ContainerNode* last_subnode);
};


#endif // !_TEXTTEMPLATOR_PARSE_RESULT_H_
