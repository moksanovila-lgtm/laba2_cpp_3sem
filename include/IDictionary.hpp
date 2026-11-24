#pragma once

template <class K, class V>
class IDictionary {
public:
    virtual ~IDictionary() = default;

    virtual int GetCount() const = 0;
    virtual V Get(const K& key) const = 0;
    virtual bool ContainsKey(const K& key) const = 0;
    virtual void Add(const K& key, V value) = 0;
    virtual void Remove(const K& key) = 0;
    virtual void GetRange(const K& low, const K& high,
                      std::function<void(const K&, const V&)> visit) const = 0;
};