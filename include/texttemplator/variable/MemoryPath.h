#ifndef _TEXTTEMPLATOR_MEMORY_PATH_H_
#define _TEXTTEMPLATOR_MEMORY_PATH_H_


#include <iostream>
#include <memory>
#include <optional>
#include <ostream>
#include <unordered_map>
#include <vector>

#include "texttemplator/Alias.h"


class MemoryPathNode {
protected:
    ts_t m_var_id;
    
public:
    MemoryPathNode(ts_t var_id): m_var_id(var_id) {}

    virtual ~MemoryPathNode() {}

    inline ts_t get_id() const {
        return m_var_id;
    }

    inline void set_id(ts_t var_id) {
        m_var_id = var_id;
    }

    virtual bool is_leaf() const = 0;

    virtual void print(ts_t i) const = 0;
};

class MemoryPathLeaf: public MemoryPathNode {
public:
    MemoryPathLeaf(ts_t var_id);

    bool is_leaf() const override {
        return true;
    }

    void print([[maybe_unused]] ts_t i) const override {
        std::cout << m_var_id;
    }
};

class Memory;

class MemoryPathAssocNode: public MemoryPathNode {
    friend Memory;
private:
    Memory* m_memory_ptr;
    std::unordered_map<str_t, std::unique_ptr<MemoryPathNode>> m_children;

    void map_subtree_ids(std::vector<ts_t>& var_ids) const;

    std::optional<ts_t> try_get_var_id_rec(const str_t& name, ts_t name_node) const;
    void set_var_id_rec(const str_t& name, ts_t name_node, ts_t var_id, std::vector<ts_t>& deleted_var_ids);

public:
    MemoryPathAssocNode(Memory* memory_ptr, ts_t var_id);

    std::optional<ts_t> try_get_var_id(const str_t& name) const;
    void set_var_id(const str_t& name, ts_t var_id, std::vector<ts_t>& deleted_var_ids);

    bool is_leaf() const override {
        return false;
    }

    void print(ts_t i) const override {
        for (const auto& pair: m_children) {
            for (ts_t c = 0; c < i; ++c) {
                std::cout << "    ";
            }
            std::cout << pair.first << ": ";
            if (!pair.second->is_leaf()) {
                std::cout << std::endl;
            }
            pair.second->print(i + 1);
            std::cout << std::endl;
        }
    }
};


#endif // !_TEXTTEMPLATOR_MEMORY_PATH_H_
