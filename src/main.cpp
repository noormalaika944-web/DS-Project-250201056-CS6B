// Course Records Search Engine: menu and command line options.
#include "memory.h"      // must be first (it includes windows.h)
#include <iomanip>
#include <iostream>
#include <map>
#include "factory.h"
#include "csv.h"
#include "benchmark.h"
#include "tests.h"
using namespace std;

string input(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

int number(const string& prompt, int low, int high) {
    while (true) {
        string line = input(prompt);
        if (!cin) return low;
        int value;
        if (toNumber(line, low, high, value)) return value;
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}

// Prints the first 30 courses of a list.
void show(const vector<Course>& list) {
    cout << left << setw(12) << "Code" << setw(32) << "Title" << setw(8) << "Dept"
         << setw(17) << "Instructor" << setw(9) << "Credits" << setw(10) << "Semester" << "Seats\n";
    for (size_t i = 0; i < list.size() && i < 30; ++i) {
        const Course& c = list[i];
        cout << left << setw(12) << c.code << setw(32) << c.title << setw(8) << c.department
             << setw(17) << c.instructor << setw(9) << c.credits << setw(10) << c.semester
             << c.seats << '\n';
    }
    cout << "Total: " << list.size() << " (showing up to 30)\n";
}

void summary(const Index& db) {
    vector<Course> all;
    db.ordered(all);
    map<string, int> departments;
    double credits = 0, seats = 0;
    for (const Course& c : all) {
        ++departments[c.department];
        credits += c.credits;
        seats += c.seats;
    }
    cout << "Total records: " << all.size() << '\n';
    if (!all.empty())
        cout << "Average credits: " << credits / all.size()
             << " | Average seats: " << seats / all.size() << '\n';
    for (const auto& [name, n] : departments) cout << "  " << name << ": " << n << '\n';
}

void addCourse(Index& db) {
    Course c;
    c.code = input("Unique code: ");
    if (c.code.empty()) { cout << "Code cannot be empty\n"; return; }
    c.title = input("Title: ");
    c.department = input("Department: ");
    c.instructor = input("Instructor: ");
    c.credits = number("Credits (1..6): ", 1, 6);
    c.semester = number("Semester (1..8): ", 1, 8);
    c.seats = number("Seats (0..1000): ", 0, 1000);
    cout << (db.insert(c) ? "Inserted\n" : "Duplicate code\n");
}

void menu() {
    int type = number("Structure (1=List, 2=BST, 3=AVL): ", 1, 3);
    auto db = create(type);
    int initial = number("Generate initial records (0..100000): ", 0, 100000);
    for (int id : shuffledIds(initial)) db->insert(makeCourse(id));
    cout << "Ready: " << db->size() << " records.\n";

    while (true) {
        cout << "\n1 Search  2 Insert  3 Delete  4 Range  5 Sorted list  6 Stats"
                "\n7 Export CSV  8 Summary  9 Credit range  10 Load CSV  0 Exit\n";
        int choice = number("Choice: ", 0, 10);
        if (choice == 0) break;
        try {
            if (choice == 1) {
                const Course* c = db->find(input("Course code: "));
                if (c) show({*c});
                else cout << "Not found\n";
            } else if (choice == 2) {
                addCourse(*db);
            } else if (choice == 3) {
                cout << (db->erase(input("Course code: ")) ? "Deleted\n" : "Not found\n");
            } else if (choice == 4) {
                int semLow = number("Min semester: ", 1, 8);
                int semHigh = number("Max semester: ", semLow, 8);
                int seatLow = number("Min seats: ", 0, 1000);
                int seatHigh = number("Max seats: ", seatLow, 1000);
                vector<Course> out;
                db->range(semLow, semHigh, seatLow, seatHigh, out);
                show(out);
            } else if (choice == 5) {
                vector<Course> out;
                db->ordered(out);
                show(out);
            } else if (choice == 6) {
                cout << "Records: " << db->size() << "  Height/chain: " << db->height()
                     << "  Rotations: " << db->rotations()
                     << "  Node memory MB: " << db->bytes() / 1048576.0 << '\n';
            } else if (choice == 7) {
                string file = input("Output file [courses_export.csv]: ");
                if (file.empty()) file = "courses_export.csv";
                exportCSV(*db, file);
                cout << "Exported " << db->size() << " records to " << file << '\n';
            } else if (choice == 8) {
                summary(*db);
            } else if (choice == 9) {
                int low = number("Min credits: ", 1, 6);
                int high = number("Max credits: ", low, 6);
                vector<Course> all, out;
                db->ordered(all);
                for (const Course& c : all)
                    if (c.credits >= low && c.credits <= high) out.push_back(c);
                show(out);
            } else if (choice == 10) {
                int loaded = 0, skipped = 0;
                importCSV(*db, input("CSV file (for example data/courses.csv): "), loaded, skipped);
                cout << "Loaded " << loaded << ", skipped " << skipped << '\n';
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';   // stay in the menu
        }
    }
}

// Peak RAM of one structure. Run once per structure so the numbers do not mix.
void memoryTest(int type, int n) {
    auto db = create(type);
    for (int id : shuffledIds(n)) db->insert(makeCourse(id));
    double mb = peakMB();
    ofstream csv("benchmarks/memory_results.csv", ios::app);
    if (!csv) throw runtime_error("Run this from the project folder (benchmarks/ not found)");
    csv << n << ',' << label(type) << ',' << mb << '\n';
    cout << "N=" << n << ' ' << label(type) << " peak RAM: " << mb << " MB\n";
}

int main(int argc, char** argv) {
    try {
        string mode = argc > 1 ? argv[1] : "";
        if (mode == "--test") selfTest();
        else if (mode == "--benchmark") benchmark(false);
        else if (mode == "--quick") benchmark(true);
        else if (mode == "--memory") {
            int type = 0, n = 0;
            if (argc != 4 || !toNumber(argv[2], 1, 3, type) || !toNumber(argv[3], 0, 100000, n))
                throw runtime_error("Use: --memory <1|2|3> <records up to 100000>");
            memoryTest(type, n);
        } else if (mode.empty()) {
            cout << "COURSE RECORD SEARCH ENGINE | C++17\n";
            menu();
        } else {
            throw runtime_error("Options: --test --quick --benchmark --memory");
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
