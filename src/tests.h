// Self test. std::set is used only as a reference to check our answers.
#pragma once
#include <iostream>
#include <random>
#include <set>
#include <stdexcept>
#include <cstdio>
#include "factory.h"
#include "csv.h"

inline void check(bool condition, const std::string& what) {
    if (!condition) throw std::runtime_error("Test failed: " + what);
}

inline void selfTest() {
    for (int type = 1; type <= 3; ++type) {
        auto db = create(type);
        std::set<std::string> expected;
        std::mt19937 rng(7);

        check(!db->find("missing") && !db->erase("missing") && db->height() == 0, "empty");

        for (int step = 0; step < 20000; ++step) {
            Course c = makeCourse(rng() % 500);
            int action = rng() % 3;
            if (action == 0) check(db->insert(c) == expected.insert(c.code).second, "insert");
            else if (action == 1) check(db->erase(c.code) == (expected.erase(c.code) == 1), "delete");
            else check((db->find(c.code) != nullptr) == (expected.count(c.code) == 1), "search");
        }

        std::vector<Course> all;
        db->ordered(all);
        check(all.size() == expected.size() && db->size() == expected.size(), "size");
        size_t i = 0;
        for (const auto& code : expected) check(all[i++].code == code, "sorted order");
        if (type == 3) check(db->height() <= 12, "AVL balance");

        // Export and load again: the records must survive.
        exportCSV(*db, "test_roundtrip.csv");
        auto copy = create(type);
        int loaded = 0, skipped = 0;
        importCSV(*copy, "test_roundtrip.csv", loaded, skipped);
        std::remove("test_roundtrip.csv");
        check(loaded == static_cast<int>(expected.size()) && skipped == 0, "CSV load");

        std::cout << label(type) << ": passed\n";
    }
    std::cout << "All tests passed.\n";
}
