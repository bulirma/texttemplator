#include "texttemplator/variable/MemoryPath.h"


#include "texttemplator/exception/MemoryException.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Memory.h"
#include <iostream>
#include <string>


MemoryPathLeaf::MemoryPathLeaf(ts_t var_id): MemoryPathNode(var_id) {}

MemoryPathAssocNode::MemoryPathAssocNode(Memory* memory_ptr, ts_t var_id):
    MemoryPathNode(var_id), m_memory_ptr(memory_ptr), m_children() {}

void MemoryPathAssocNode::map_subtree_ids(std::vector<ts_t>& var_ids) const {
    for (const auto& pair: m_children) {
        if (pair.second->is_leaf()) {
            var_ids.push_back(pair.second->get_id());
            continue;
        }
        dynamic_cast<MemoryPathAssocNode*>(pair.second.get())->map_subtree_ids(var_ids);
    }
}

std::optional<ts_t> MemoryPathAssocNode::try_get_var_id_rec(const str_t& name, ts_t name_node) const {
    ts_t pivot = name.substr(name_node).find(DOT_CHAR);
    if (pivot != std::string::npos) {
        str_t node_name = name.substr(name_node, pivot - name_node);
        auto it = m_children.find(node_name);
        if (it == m_children.end()) {
            return std::nullopt;
        } else if (it->second->is_leaf()) {
            throw MemoryException::access_error_variable_is_not_assoc(node_name);
        }
        return dynamic_cast<MemoryPathAssocNode*>(it->second.get())->try_get_var_id_rec(name, pivot + 1);
    }
    str_t leaf_name = name.substr(name_node);
    auto it = m_children.find(leaf_name);
    if (it == m_children.end()) {
        return std::nullopt;
    }
    return it->second->get_id();
}

void MemoryPathAssocNode::set_var_id_rec(
    const str_t& name, ts_t name_node, ts_t var_id, std::vector<ts_t>& deleted_var_ids) {
    try {
        ts_t pivot = name.substr(name_node).find(DOT_CHAR);
        if (pivot != std::string::npos) {
            str_t node_name = name.substr(name_node, pivot - name_node);
            auto it = m_children.find(node_name);
            if (it == m_children.end()) {
                m_memory_ptr->new_assoc_var_id(this, node_name);
                it = m_children.find(node_name);
            } else if (it->second->is_leaf()) {
                deleted_var_ids.push_back(it->second->get_id());
                m_memory_ptr->new_assoc_var_id(this, node_name);
                it = m_children.find(node_name);
            }
            MemoryPathAssocNode* node = dynamic_cast<MemoryPathAssocNode*>(it->second.get());
            node->set_var_id_rec(name, pivot + 1, var_id, deleted_var_ids);
            return;
        }
        str_t leaf_name = name.substr(name_node);
        auto it = m_children.find(leaf_name);
        if (it == m_children.end()) {
            m_children.emplace(leaf_name, std::make_unique<MemoryPathLeaf>(var_id));
        } else {
            if (!it->second->is_leaf()) {
                dynamic_cast<MemoryPathAssocNode*>(it->second.get())->map_subtree_ids(deleted_var_ids);
                m_children[leaf_name] = std::make_unique<MemoryPathLeaf>(var_id);
            } else {
                it->second->set_id(var_id);
            }
        }
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(name, e.what());
    }
}

std::optional<ts_t> MemoryPathAssocNode::try_get_var_id(const str_t& name) const {
    return try_get_var_id_rec(name, 0);
}

void MemoryPathAssocNode::set_var_id(const str_t& name, ts_t var_id, std::vector<ts_t>& deleted_var_ids) {
    set_var_id_rec(name, 0, var_id, deleted_var_ids);
}
