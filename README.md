# Student Course Management System

Console app (C++17) for CSCI 207 Data Structures. Manage students, courses, enrollments and per-course waitlists from a menu.

## Data structures

| Part | Structure |
|------|-----------|
| Students | Singly linked list |
| Courses | Binary search tree keyed by course ID |
| Course lookup | `unordered_map` (hash table) pointing at the BST nodes |
| Enrollments | Doubly linked list |
| Waitlist | Linked-list queue, one per course |

## Fixes made in 2026

1. **BST delete with two children:** the node now takes the in-order successor's data before the successor is removed. Before, the wrong course was deleted and the hash table kept a dangling pointer. The hash table now shares the tree's nodes.
2. **Unknown course:** `validatePrerequisites` uses `find()` and rejects missing courses. `operator[]` used to insert a null pointer that was then dereferenced.
3. **Prerequisites:** only completed enrollments count (menu option 13 marks one completed). Being enrolled no longer satisfies a prerequisite.
4. Removed the stack in prerequisite checking; a plain loop does the same job.
5. **Waitlist and capacity:** each course has a capacity and its own waitlist. Enrolling in a full course joins its waitlist.
6. All nodes are freed at exit.

## Build

```bash
g++ -std=c++17 -Wall src/main.cpp -o courses
./courses
```

Or open `CourseManagement.sln` in Visual Studio 2022.
