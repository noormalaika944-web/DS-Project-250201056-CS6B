// Course record, the common interface, and the synthetic data generator.
#pragma once
#include <string>
#include <vector>

struct Course {
    std::string code, title, department, instructor;
    int credits, semester, seats;
};

// All three structures offer the same operations, so they can be compared fairly.
class Index {
public:
    virtual ~Index() = default;
    virtual bool insert(const Course& c) = 0;               // false if code already exists
    virtual bool erase(const std::string& code) = 0;        // false if code not found
    virtual const Course* find(const std::string& code) const = 0;
    virtual void ordered(std::vector<Course>& out) const = 0;  // sorted by code
    virtual void range(int semLow, int semHigh, int seatLow, int seatHigh,
                       std::vector<Course>& out) const = 0;
    virtual int height() const = 0;
    virtual size_t size() const = 0;
    virtual size_t bytes() const = 0;                       // estimated node memory
    virtual long long rotations() const { return 0; }
};

inline bool matches(const Course& c, int semLow, int semHigh, int seatLow, int seatHigh) {
    return c.semester >= semLow && c.semester <= semHigh &&
           c.seats >= seatLow && c.seats <= seatHigh;
}

// The same id always produces the same course.
inline Course makeCourse(int id) {
    static const char* departments[] = {"CS", "MATH", "PHYS", "ENG", "BUS", "BIO", "CHEM", "STAT"};
    static const char* titles[] = {"Algorithms", "Database Systems", "Networks", "Calculus",
                                   "Software Engineering", "Statistics", "Operating Systems",
                                   "Research Methods"};
    Course c;
    c.code = "CRS" + std::to_string(100000 + id);
    c.title = std::string(titles[id % 8]) + " Section " + std::to_string(id % 20);
    c.department = departments[id % 8];
    c.instructor = "Instructor " + std::to_string(id % 250);
    c.credits = 1 + id % 4;
    c.semester = 1 + (id / 7) % 8;
    c.seats = static_cast<int>(10 + (id * 37LL) % 191);
    return c;
}
