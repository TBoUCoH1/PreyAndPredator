#ifndef SIMPLEMAP_H
#define SIMPLEMAP_H

#include "DynamicArray.h"

template <typename Key, typename Value>
class SimpleMap {
private:
    struct Pair {
        Key key;
        Value value;
    };
    DynamicArray<Pair> pairs;

public:
    Value& operator[](const Key& key) {
        for (int i = 0; i < pairs.get_size(); ++i) {
            if (pairs[i].key == key) {
                return pairs[i].value;
            }
        }
        Pair new_pair;
        new_pair.key = key;
        new_pair.value = Value();
        pairs.push_back(new_pair);
        return pairs[get_size() - 1].value;
    }

    int get_size() const {
        return pairs.get_size();
    }
    
    auto begin() { return pairs.begin(); }
    auto end() { return pairs.end(); }
};

#endif
