# CS210 Final Project: Campus Resource and Route Manager

## Problem

Students need one tool to search campus resources, organize study tasks, process service requests, and find efficient routes between campus buildings. This C++17 program solves that problem with the data structures studied in CS210.

## Build and run

From the repository root:

```bash
make
./campus_manager
```

Run the representative tests with:

```bash
make tests
```

Direct compilation is also supported:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic cpp/main.cpp cpp/src/CampusApp.cpp -Icpp/include -o campus_manager
```

## Data structure roles

- Linked list: stores study tasks and visited locations.
- Stack: stores undo actions for the latest task operation.
- Queue: processes service requests in first-in-first-out order.
- Hash table: looks up campus resources using separate chaining.
- Binary search tree: orders tasks by deadline week.
- Weighted graph: represents campus buildings and uses Dijkstra's algorithm for shortest routes.

## Files

- `cpp/main.cpp`: interactive menu and complete user flow.
- `cpp/tests.cpp`: representative end-to-end assertions.
- `cpp/include/DataStructures.hpp`: data structure interfaces.
- `cpp/include/CampusApp.hpp`: application interface.
- `cpp/src/CampusApp.cpp`: application and algorithm implementations.

## Sample run

```text
Campus Resource and Route Manager
1. Search campus resource
2. Find shortest route
3. Add study task
4. List tasks by deadline
5. Process service request
6. Undo last task action
0. Exit
```

## Complexity

Hash-table lookup is O(1) average-case and O(n) worst-case. Stack and queue operations are O(1). Binary-search-tree insertion is O(h), and in-order traversal is O(n). Dijkstra's algorithm with a priority queue is O((V + E) log V), with O(V + E) graph space.

## Future improvements

Future work could add persistent file storage, more campus locations, stronger input validation, and a graphical user interface.
