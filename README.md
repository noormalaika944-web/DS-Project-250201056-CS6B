# Course Records Search Engine (C++17)

Compares three from-scratch structures on the same synthetic course records:
singly linked list, unbalanced BST and AVL tree, at N = 10k, 25k, 50k and 100k.

## Build and run (from this folder)

    g++ -std=c++17 -O2 -Wall -Wextra src/main.cpp -o course_engine
    ./course_engine --test        # correctness tests
    ./course_engine               # interactive menu
    ./course_engine --quick       # N = 10k only
    ./course_engine --benchmark   # all sizes
    ./course_engine --memory 3 100000   # peak RAM: 1=List, 2=BST, 3=AVL

On Windows use `-o course_engine.exe` and `.\course_engine.exe`.

Dataset file: `python data_scripts/generate_dataset.py 100000`, then menu option 10
(start with 0 generated records).

## Files

| File | Contents |
|---|---|
| src/course.h | Record, common interface, generator |
| src/linked_list.h, bst.h, avl.h | The three structures |
| src/factory.h | Creates a structure by number |
| src/csv.h | CSV export and load |
| src/benchmark.h | Timing experiments |
| src/memory.h | Peak RAM |
| src/tests.h | Self test |
| src/main.cpp | Menu and options |

## Complexity (by course code)

| Operation | List | BST average / worst | AVL worst |
|---|---|---|---|
| Search, insert, delete | O(N) | O(log N) / O(N) | O(log N) |
| Range by semester and seats | O(N) | O(N) | O(N) |
| Sorted listing | O(N log N) | O(N) | O(N) |
| Space | O(N) | O(N) | O(N) |

## Notes
- Data is synthetic. Range queries check every record because the key is the course code.
- Timings are single runs; repeat and compare them.
- `--memory` reports the peak of the whole process, including program overhead and the list of ids.
- Benchmark summary table: to be added from your own run.
