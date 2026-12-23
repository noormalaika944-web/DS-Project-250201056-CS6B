// Structure 3: AVL tree. It is a BST that rebalances after every insert and delete.
// Search, listing and range are inherited from BSTIndex.
#pragma once
#include "bst.h"

class AVLIndex : public BSTIndex {
    long long turns = 0;

    static int h(Node* n) { return n ? n->h : 0; }
    static void update(Node* n) { n->h = 1 + std::max(h(n->left), h(n->right)); }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        update(y);
        update(x);
        ++turns;
        return x;                             // new root of this subtree
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        update(x);
        update(y);
        ++turns;
        return y;
    }

    Node* rebalance(Node* n) {
        update(n);
        int balance = h(n->left) - h(n->right);
        if (balance > 1) {                                            // left heavy
            if (h(n->left->left) < h(n->left->right)) n->left = rotateLeft(n->left);       // LR
            return rotateRight(n);                                                        // LL
        }
        if (balance < -1) {                                           // right heavy
            if (h(n->right->right) < h(n->right->left)) n->right = rotateRight(n->right);  // RL
            return rotateLeft(n);                                                         // RR
        }
        return n;
    }

    Node* add(Node* n, const Course& c, bool& added) {
        if (!n) { added = true; return new Node(c); }
        if (c.code < n->course.code) n->left = add(n->left, c, added);
        else if (c.code > n->course.code) n->right = add(n->right, c, added);
        return rebalance(n);
    }

    Node* remove(Node* n, const std::string& code, bool& removed) {
        if (!n) return nullptr;
        if (code < n->course.code) n->left = remove(n->left, code, removed);
        else if (code > n->course.code) n->right = remove(n->right, code, removed);
        else {
            removed = true;
            if (!n->left || !n->right) {
                Node* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            Node* next = n->right;
            while (next->left) next = next->left;
            n->course = next->course;
            bool ignored = false;
            n->right = remove(n->right, n->course.code, ignored);
        }
        return rebalance(n);
    }

public:
    bool insert(const Course& c) override {
        bool added = false;
        root = add(root, c, added);
        if (added) ++count;
        return added;
    }

    bool erase(const std::string& code) override {
        bool removed = false;
        root = remove(root, code, removed);
        if (removed) --count;
        return removed;
    }

    int height() const override { return h(root); }
    long long rotations() const override { return turns; }
};
