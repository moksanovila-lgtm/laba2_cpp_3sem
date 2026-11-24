#pragma once

#include <string>
#include "IDictionary.hpp"
#include "TreeIndex.hpp"
#include "Person.hpp"
#include "ExtractKey.hpp"
#include "ArraySequence.hpp"

class PersonIndexer {
private:
    ArraySequence<std::pair<std::string, IDictionary<std::string, ArraySequence<int>>*>> indices;

    void Clear();

public:
    PersonIndexer() = default;
    ~PersonIndexer() { Clear(); }

    PersonIndexer(const PersonIndexer&) = delete;
    PersonIndexer& operator=(const PersonIndexer&) = delete;

    void Build(const ArraySequence<Person>& data, 
               const ArraySequence<std::string>& attributes,
               int currentYear);

    IDictionary<std::string, ArraySequence<int>>* GetIndex(const std::string& attribute);
    ArraySequence<std::string> GetAttributes() const;
};


inline void PersonIndexer::Clear() {
    for (int i = 0; i < indices.GetCount(); i++) {
        delete indices.Get(i).second;
    }
    indices = ArraySequence<std::pair<std::string, IDictionary<std::string, ArraySequence<int>>*>>();
}

inline void PersonIndexer::Build(const ArraySequence<Person>& data, 
                                 const ArraySequence<std::string>& attributes,
                                 int currentYear) 
{
    Clear(); 
    for (int a = 0; a < attributes.GetCount(); a++) {
        std::string attr = attributes.Get(a);
        IDictionary<std::string, ArraySequence<int>>* index = 
            new TreeIndex<std::string, ArraySequence<int>>();
        for (int i = 0; i < data.GetCount(); i++) {
            const Person& p = data.Get(i);
            std::string key = ExtractKey(p, attr, currentYear);
            ArraySequence<int> value;
            value.PushBack(i);
            index->Add(key, value);
        }
        indices.Append({attr, index});
    }
}

inline IDictionary<std::string, ArraySequence<int>>* PersonIndexer::GetIndex(const std::string& attribute) {
    for (int i = 0; i < indices.GetCount(); i++) {
        if (indices.Get(i).first == attribute) {
            return indices.Get(i).second;
        }
    }
    return nullptr;
}

inline ArraySequence<std::string> PersonIndexer::GetAttributes() const {
    ArraySequence<std::string> result;
    for (int i = 0; i < indices.GetCount(); i++) {
        result.Append(indices.Get(i).first);
    }
    return result;
}