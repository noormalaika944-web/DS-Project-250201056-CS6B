// Structure 1: singly linked list (the baseline).
#pragma once
#include <algorithm>
#include "course.h"

class ListIndex : public Index {
    struct Node { Course course; Node* next; };
    Node* head = nullptr;
    size_t count = 0;

public:
    ~ListIndex() override {
        while (head) {
            Node* old = head;
            head = head->next;
            delete old;
        }
    }

    bool insert(const Course& c) override {
        if (find(c.code)) return false;       // O(N) duplicate check
        head = new Node{c, head};             // add at the front
        ++count;
        return true;
    }

    bool erase(const std::string& code) override {
        Node** link = &head;                  // the pointer that points at the current node
        while (*link && (*link)->course.code != code) link = &(*link)->next;
        if (!*link) return false;
        Node* old = *link;
        *link = old->next;                    // unlink, then free
        delete old;
        --count;
        return true;
    }

    const Course* find(const std::string& code) const override {
        for (Node* n = head; n; n = n->next)
            if (n->course.code == code) return &n->course;
        return nullptr;
    }

    void ordered(std::vector<Course>& out) const override {
        for (Node* n = head; n; n = n->next) out.push_back(n->course);
        std::sort(out.begin(), out.end(),
                  [](const Course& a, const Course& b) { return a.code < b.code; });
    }

    void range(int semLow, int semHigh, int seatLow, int seatHigh,
               std::vector<Course>& out) const override {
        for (Node* n = head; n; n = n->next)
            if (matches(n->course, semLow, semHigh, seatLow, seatHigh)) out.push_back(n->course);
    }

    int height() const override { return static_cast<int>(count); }  // chain length
    size_t size() const override { return count; }
    size_t bytes() const override { return count * sizeof(Node); }
};
