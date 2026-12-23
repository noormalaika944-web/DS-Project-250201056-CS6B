// Structure 2: binary search tree without balancing.
// It uses loops instead of recursion, so a very tall tree cannot overflow the call stack.
#pragma once
#include <algorithm>
#include "course.h"

class BSTIndex : public Index {
protected:
    struct Node {
        Course course;
        Node* left = nullptr;
        Node* right = nullptr;
        int h = 1;                            // used by the AVL tree
        explicit Node(const Course& c) : course(c) {}
    };
    Node* root = nullptr;
    size_t count = 0;

    // Our own small stack, used to walk the tree.
    struct Stack {
        struct Item { Node* node; int depth; Item* next; };
        Item* top = nullptr;
        bool empty() const { return !top; }
        void push(Node* node, int depth = 1) { top = new Item{node, depth, top}; }
        Item pop() {
            Item item = *top;
            delete top;
            top = item.next;
            return item;
        }
    };

    // In-order walk: left subtree, node, right subtree.
    template <class Visit>
    void walk(Visit visit) const {
        Stack stack;
        Node* n = root;
        while (n || !stack.empty()) {
            while (n) { stack.push(n); n = n->left; }
            n = stack.pop().node;
            visit(n->course);
            n = n->right;
        }
    }

public:
    ~BSTIndex() override {
        Stack stack;
        if (root) stack.push(root);
        while (!stack.empty()) {
            Node* n = stack.pop().node;
            if (n->left) stack.push(n->left);
            if (n->right) stack.push(n->right);
            delete n;
        }
    }

    bool insert(const Course& c) override {
        Node** link = &root;
        while (*link) {
            if (c.code == (*link)->course.code) return false;
            link = c.code < (*link)->course.code ? &(*link)->left : &(*link)->right;
        }
        *link = new Node(c);
        ++count;
        return true;
    }

    bool erase(const std::string& code) override {
        Node** link = &root;
        while (*link && (*link)->course.code != code)
            link = code < (*link)->course.code ? &(*link)->left : &(*link)->right;
        if (!*link) return false;

        Node* target = *link;
        if (target->left && target->right) {
            // Two children: copy the in-order successor here, then remove the successor.
            Node** next = &target->right;
            while ((*next)->left) next = &(*next)->left;
            target->course = (*next)->course;
            link = next;
            target = *next;
        }
        *link = target->left ? target->left : target->right;
        delete target;
        --count;
        return true;
    }

    const Course* find(const std::string& code) const override {
        Node* n = root;
        while (n) {
            if (code == n->course.code) return &n->course;
            n = code < n->course.code ? n->left : n->right;
        }
        return nullptr;
    }

    void ordered(std::vector<Course>& out) const override {
        walk([&](const Course& c) { out.push_back(c); });
    }

    void range(int semLow, int semHigh, int seatLow, int seatHigh,
               std::vector<Course>& out) const override {
        walk([&](const Course& c) {
            if (matches(c, semLow, semHigh, seatLow, seatHigh)) out.push_back(c);
        });
    }

    int height() const override {
        int best = 0;
        Stack stack;
        if (root) stack.push(root, 1);
        while (!stack.empty()) {
            auto item = stack.pop();
            best = std::max(best, item.depth);
            if (item.node->left) stack.push(item.node->left, item.depth + 1);
            if (item.node->right) stack.push(item.node->right, item.depth + 1);
        }
        return best;
    }

    size_t size() const override { return count; }
    size_t bytes() const override { return count * sizeof(Node); }
};
