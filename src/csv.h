// Saving and loading course records as CSV files.
#pragma once
#include <fstream>
#include <stdexcept>
#include "course.h"

inline std::string quoted(const std::string& s) {
    std::string out = "\"";
    for (char ch : s) {
        if (ch == '"') out += '"';            // a quote is written twice
        out += ch;
    }
    return out + "\"";
}

inline void exportCSV(const Index& db, const std::string& filename) {
    std::ofstream file(filename);
    if (!file) throw std::runtime_error("Cannot write " + filename);
    file << "code,title,department,instructor,credits,semester,seats\n";
    std::vector<Course> all;
    db.ordered(all);
    for (const Course& c : all)
        file << quoted(c.code) << ',' << quoted(c.title) << ',' << quoted(c.department) << ','
             << quoted(c.instructor) << ',' << c.credits << ',' << c.semester << ','
             << c.seats << '\n';
}

// Splits one CSV line, keeping commas that are inside quotes.
inline std::vector<std::string> splitLine(const std::string& line) {
    std::vector<std::string> fields(1);
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == '"') {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"') { fields.back() += '"'; ++i; }
            else inQuotes = !inQuotes;
        } else if (ch == ',' && !inQuotes) {
            fields.push_back("");
        } else if (ch != '\r') {
            fields.back() += ch;
        }
    }
    return fields;
}

// Whole-string number check with limits.
inline bool toNumber(const std::string& s, int low, int high, int& value) {
    try {
        size_t used = 0;
        long long x = std::stoll(s, &used);
        if (used != s.size() || x < low || x > high) return false;
        value = static_cast<int>(x);
        return true;
    } catch (...) {
        return false;
    }
}

// Reads records into db. Bad rows and duplicate codes are counted as skipped.
inline void importCSV(Index& db, const std::string& filename, int& loaded, int& skipped) {
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("Cannot open " + filename);
    loaded = skipped = 0;
    std::string line;
    std::getline(file, line);                 // header row
    while (std::getline(file, line)) {
        std::vector<std::string> f = splitLine(line);
        Course c;
        bool ok = f.size() == 7 && !f[0].empty() && toNumber(f[4], 1, 6, c.credits) &&
                  toNumber(f[5], 1, 8, c.semester) && toNumber(f[6], 0, 1000, c.seats);
        if (ok) {
            c.code = f[0];
            c.title = f[1];
            c.department = f[2];
            c.instructor = f[3];
            ok = db.insert(c);
        }
        if (ok) ++loaded;
        else ++skipped;
    }
}
