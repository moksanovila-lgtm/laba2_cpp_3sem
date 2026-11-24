#pragma once

#include <stdexcept>
#include "IDictionary.hpp"
#include "binary_tree.hpp" 
#include "ArraySequence.hpp"

template <typename K, typename V>
class TreeIndex : public IDictionary<K, V> {
private:
    BinaryTree<K, V> tree;

public:
    TreeIndex() = default;
    ~TreeIndex() override = default;

    int GetCount() const override { return static_cast<int>(tree.Size()); }
    V Get(const K& key) const override { return tree.GetValue(key); }
    bool ContainsKey(const K& key) const override { return tree.Find(key); }
    void Add(const K& key, V value) override;
    void Remove(const K& key) override { tree.Erase(key); }
    void GetRange(const K& low, const K& high,
              std::function<void(const K&, const V&)> visit) const override;
};


template <class K, class V>
inline void TreeIndex<K, V>::Add(const K& key, V value) {
    if (tree.Find(key)) {
        V existing = tree.GetValue(key);
        for (int i = 0; i < value.GetCount(); ++i) {
            existing.PushBack(value.Get(i));
        }
        tree.Update(key, existing);
    } else {
        tree.Insert(key, value);
    }
}

template <class K, class V>
inline void TreeIndex<K, V>::GetRange(const K& low, const K& high,
              std::function<void(const K&, const V&)> visit) const {
    tree.GetRange(low, high, visit);
}

