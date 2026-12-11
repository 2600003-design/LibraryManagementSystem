#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <string>

template <typename T>
T* findById(const std::vector<T*>& list, const std::string& id) {
    for (T* item : list) {
        if (item != nullptr && item->getId() == id) {
            return item;
        }
    }
    return nullptr;
}

#endif