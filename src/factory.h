// Creates a structure by number: 1 = list, 2 = BST, 3 = AVL.
#pragma once
#include <memory>
#include "linked_list.h"
#include "avl.h"

inline std::unique_ptr<Index> create(int type) {
    if (type == 1) return std::make_unique<ListIndex>();
    if (type == 2) return std::make_unique<BSTIndex>();
    return std::make_unique<AVLIndex>();
}

inline std::string label(int type) {
    return type == 1 ? "LinkedList" : type == 2 ? "BST" : "AVL";
}
