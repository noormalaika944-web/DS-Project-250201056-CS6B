// Timing experiments. Results are written to the benchmarks folder.
#pragma once
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include "factory.h"

template <class Work>
double timeMs(Work work) {
    auto start = std::chrono::steady_clock::now();
    work();
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
}

// Ids 0..n-1 in a fixed random order, so every structure gets the same input.
inline std::vector<int> shuffledIds(int n) {
    std::vector<int> ids(n);
    for (int i = 0; i < n; ++i) ids[i] = i;
    std::mt19937 rng(2026);
    std::shuffle(ids.begin(), ids.end(), rng);
    return ids;
}

struct Operation { char type; Course course; };   // S = search, I = insert, D = delete

// 10,000 mixed operations: 50% search, 25% insert, 25% delete.
inline std::vector<Operation> mixedWorkload(const std::vector<int>& ids) {
    std::vector<Operation> ops;
    int n = static_cast<int>(ids.size());
    std::vector<int> newIds = shuffledIds(2500);   // new codes arrive in random order
    for (int i = 0; i < 2500; ++i) {
        Course present = makeCourse(ids[(i * 3LL + 1) % n]);
        Course missing = makeCourse(ids[(i * 7LL) % n]);
        missing.code += "x";                       // falls between real codes
        ops.push_back({'S', present});
        ops.push_back({'I', makeCourse(n + newIds[i])});   // new record
        ops.push_back({'S', missing});
        ops.push_back({'D', makeCourse(ids[i])});  // existing record
    }
    return ops;
}

inline void benchmarkOne(std::ofstream& csv, int type, const std::string& order,
                         const std::vector<int>& ids) {
    int n = static_cast<int>(ids.size());
    auto db = create(type);

    // Prepare all inputs first, so that making them is not timed.
    std::vector<Course> records;
    for (int id : ids) records.push_back(makeCourse(id));
    std::vector<int> randomIds = shuffledIds(n);
    std::vector<std::string> queries;
    for (int i = 0; i < 10000; ++i) {
        std::string code = makeCourse(randomIds[(i * 47LL) % n]).code;
        if (i % 2) code += "x";                    // half of the searches fail
        queries.push_back(code);
    }
    std::vector<Operation> ops = mixedWorkload(randomIds);

    auto row = [&](const std::string& operation, double ms, size_t operations) {
        csv << n << ',' << order << ',' << label(type) << ',' << operation << ',' << ms << ','
            << operations << ',' << db->height() << ',' << db->rotations() << ','
            << db->bytes() / 1048576.0 << '\n';
        std::cout << "N=" << n << ' ' << order << ' ' << label(type) << ' ' << operation << ": "
                  << ms << " ms (height " << db->height() << ")\n";
    };

    double ms = timeMs([&] { for (const Course& c : records) db->insert(c); });
    row("bulk_insert", ms, n);

    int found = 0;
    ms = timeMs([&] { for (const auto& q : queries) if (db->find(q)) ++found; });
    if (found != 5000) throw std::runtime_error("Search check failed");
    row("search_10000", ms, queries.size());

    std::vector<Course> out;
    ms = timeMs([&] { db->range(3, 6, 40, 120, out); });
    row("range_query", ms, 1);

    out.clear();
    ms = timeMs([&] { db->ordered(out); });
    row("sorted_listing", ms, 1);

    ms = timeMs([&] {
        for (const Operation& op : ops) {
            if (op.type == 'S') db->find(op.course.code);
            else if (op.type == 'I') db->insert(op.course);
            else db->erase(op.course.code);
        }
    });
    if (db->size() != static_cast<size_t>(n)) throw std::runtime_error("Mixed workload check failed");
    row("mixed_10000", ms, ops.size());
}

// quick = only N = 10,000 (useful during the viva)
inline void benchmark(bool quick) {
    std::ofstream csv("benchmarks/benchmark_results.csv");
    if (!csv) throw std::runtime_error("Run this from the project folder (benchmarks/ not found)");
    csv << "N,insert_order,structure,operation,time_ms,operations,height,rotations,node_MB\n";
    csv << std::fixed << std::setprecision(6);

    for (int n : {10000, 25000, 50000, 100000}) {
        for (int type = 1; type <= 3; ++type) benchmarkOne(csv, type, "random", shuffledIds(n));
        if (quick) break;
    }

    // Worst case for the BST: records arrive already sorted.
    std::vector<int> sorted(10000);
    for (int i = 0; i < 10000; ++i) sorted[i] = i;
    for (int type = 1; type <= 3; ++type) benchmarkOne(csv, type, "sorted", sorted);

    std::cout << "Saved benchmarks/benchmark_results.csv\n";
}
