#include "texttemplator/ast/parser/ParseResult.h"


ParseContainerResult::ParseContainerResult(const_token_list_it_t it):
    m_it(it),
    m_means(YieldResultMeansType::NORMAL),
    m_block_continue(false),
    m_last_subnode(nullptr) {}

ParseContainerResult::ParseContainerResult(const_token_list_it_t it,
                                           YieldResultMeansType means,
                                           bool block_continue,
                                           ContainerNode* last_subnode):
    m_it(it),
    m_means(means),
    m_block_continue(block_continue),
    m_last_subnode(last_subnode) {}

ControlDirectiveParserResult::ControlDirectiveParserResult(const_token_list_it_t it):
    m_it(it),
    m_means(YieldResultMeansType::NORMAL),
    m_is_block_end(false),
    m_trim_next_text_node_left(false),
    m_last_subnode(nullptr) {}

ControlDirectiveParserResult::ControlDirectiveParserResult(const_token_list_it_t it,
                                                           YieldResultMeansType means,
                                                           bool is_block_end,
                                                           bool trim_next_text_node_left,
                                                           ContainerNode* last_subnode):
    m_it(it),
    m_means(means),
    m_is_block_end(is_block_end),
    m_trim_next_text_node_left(trim_next_text_node_left),
    m_last_subnode(last_subnode) {}

