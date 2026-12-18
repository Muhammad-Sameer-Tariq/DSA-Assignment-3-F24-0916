# DSA-Assignment-3-F24-0916

**Course:** Data Structures and Algorithms
**Assignment:** Assignment 3 – Implementation of Data Structures in Real-World Systems
**Assigned System:** Ride-Hailing Dispatch System (Units digit U = 6)

| | |
|---|---|
| **Student Name** | Muhammad Sameer Tariq |
| **University Roll Number** | F24-0916 |
| **Section** | BSCS 5th C |
| **University** | University of Haripur – Department of Information Technology |
| **Submission Date** | 18 December 2026 |

## Personalized Parameters

Last two digits of roll number F24-0916 → **RR = 16, T = 1, U = 6**

| Parameter | Value | Calculation |
|---|---|---|
| Assigned system | Ride-Hailing Dispatch System | U = 6 |
| Number of records | **9** | N = 8 + (RR mod 5) = 8 + (16 mod 5) = 8 + 1 |
| Record IDs | 1601 … 1609 | RR (16) joined with two-digit sequence k |
| Priority(k) | P1/P2/P3 | ((k × (U + 2) + T) mod 3) + 1 = ((k × 8 + 1) mod 3) + 1 |
| VIP Record ID | 1699 (Priority 1) | RR joined with 99 |
| Existing SearchID | 1608 | RR + ((RR mod N) + 1) = 16 + ((16 mod 9) + 1) = 1608 |
| MissingID | 1600 | RR + 00 |

Priority values: 1601→1, 1602→3, 1603→2, 1604→1, 1605→3, 1606→2, 1607→1, 1608→3, 1609→2

## Project Description

A menu-driven C++ application that simulates the booking and dispatch workflow of a
**Ride-Hailing Dispatch System** for Dera Ismail Khan. Each ride request stores a Record ID,
passenger name, pickup/drop-off route, ride type and priority level. Record 1 is
*Muhammad Sameer Tariq*; the remaining records use realistic fictional names and routes.
All data structures and algorithms are implemented from scratch — **no STL containers or
built-in algorithms are used**.

When the program starts it prints the mandatory banner with the student's name, roll number,
`ASSIGNMENT 3` and the current system date/time read automatically with `ctime`.

## Implemented Data Structures and Operations

| Part | Data Structure | Operations | Files |
|---|---|---|---|
| 1 | Queue using a singly linked list (FIFO) | `enqueue()`, `dequeue()`, `front()`, `rear()`, `isEmpty()`, `display()` | `Source_Code/Assignment3.cpp` |
| 2 | Priority queue using a sorted singly linked list (stable for equal priorities) | `insert()`, `serve()`, `display()` | same |
| 3 | Deque using a doubly linked list | `insertFront()`, `insertRear()`, `deleteFront()`, `deleteRear()`, `display()` | same |
| 4 | Linear search + binary search on an array; hand-written bubble sort by Record ID | `linearSearch()`, `sortById()`, `binarySearch()` with low/mid/high trace and comparison counts | same |
| 5 | Reflection (printed by the program and included in the report) | — | same |

## How to Compile and Run

Requirements: a C++ compiler (g++ 7+ or any C++11 compiler).

```bash
# Compile
g++ -std=c++11 -Wall -Wextra -o Assignment3 Source_Code/Assignment3.cpp

# Run (Linux / macOS)
./Assignment3

# Run (Windows, after compiling with MinGW: g++ -std=c++11 -o Assignment3.exe Source_Code\Assignment3.cpp)
Assignment3.exe
```

### Main Menu

```
 1. Part 1 - Queue using Singly Linked List (FIFO)
 2. Part 2 - Priority Queue using Sorted Linked List
 3. Part 3 - Deque using Doubly Linked List
 4. Part 4 - Searching (Linear Search & Binary Search)
 5. Part 5 - Reflection
 6. Run Complete Demonstration (All Parts)
 7. Show Personalized Parameters & Generated Records
 0. Exit
```

Choose **6** to execute all parts in sequence, or choose **7** first to display the personalized
parameters and generated records.

## Key Results

* **Part 1 (Queue):** after enqueueing 1601–1609 the queue has front 1601, rear 1609, size 9.
  Dequeue #1 removes 1601 → front 1602, rear 1609, size 8. Dequeue #2 removes 1602 → front 1603,
  size 7. Dequeue #3 removes 1603 → front 1604, size 6. After emptying, a further dequeue reports
  **Queue Underflow – the queue is empty**.
* **Part 2 (Priority Queue):** after all insertions the sorted list is
  1601(P1) → 1604(P1) → 1607(P1) → 1603(P2) → 1606(P2) → 1609(P2) → 1602(P3) → 1605(P3) → 1608(P3).
  Equal-priority records keep arrival order because insertion walks past nodes with priority `<=`
  the new priority. Serving order is the same sequence: 1601, 1604, 1607, 1603, 1606, 1609, 1602, 1605, 1608.
* **Part 3 (Deque):** 1601…1609 inserted at rear → insertFront(1699) → deleteRear() removes 1609
  → deleteFront() removes 1699 → urgent 1610 inserted at front → alternating deletions empty the deque.
* **Part 4 (Searching):** Linear search for 1608: **FOUND at index 7, 8 comparisons**. Linear search
  for 1600: **NOT FOUND, 9 comparisons**. Binary search for 1608: low/mid/high = 0/4/8 → 5/6/8 → 7/7/8,
  **FOUND, 3 comparisons**. Binary search for 1600: 0/4/8 → 0/1/3 → 0/0/0, **NOT FOUND, 3 comparisons**.

## Repository Structure

```
DSA-Assignment-3-F24-0916/
|
|-- README.md
|-- Source_Code/
|   |-- Assignment3.cpp
|-- Screenshots/
|   |-- Part1_Queue_LinkedList/
|   |-- Part2_PriorityQueue_SortedList/
|   |-- Part3_Deque/
|   |-- Part4_Searching/
|   |-- Part5_Reflection/
|-- Report/
    |-- Assignment3_Report.pdf
```

## Screenshot Naming Guide

Capture **full-screen** screenshots (editor with filename, terminal, taskbar and system clock
visible) and save them as:

| File | Shows |
|---|---|
| `Screenshots/Part1_Queue_LinkedList/01_enqueue_display.png` | Banner, enqueue of all 9 records, complete queue (Screenshot 3.1) |
| `Screenshots/Part1_Queue_LinkedList/02_dequeue_underflow.png` | Three dequeues with front/rear/size and underflow (Screenshot 3.2) |
| `Screenshots/Part2_PriorityQueue_SortedList/01_insert_display.png` | Priority queue after each insertion (Screenshot 3.3) |
| `Screenshots/Part2_PriorityQueue_SortedList/02_serving_order.png` | Serving all records and serving order (Screenshot 3.4) |
| `Screenshots/Part3_Deque/01_deque_operations.png` | insertFront/insertRear/deleteFront/deleteRear demonstrations (Screenshot 3.5) |
| `Screenshots/Part4_Searching/01_linear_search.png` | Linear search results and comparisons (Screenshot 3.6) |
| `Screenshots/Part4_Searching/02_binary_search.png` | Binary search iterations with low/mid/high (Screenshot 3.7) |
| `Screenshots/Part5_Reflection/01_reflection_output.png` | Part 5 reflection output (optional) |

> The hand-drawn priority-queue diagram (first four records) is drawn in pen on the printed
> report page and is not part of the repository screenshots folder.

## Report

The complete report is `Report/Assignment3_Report.pdf`. Screenshots 3.1 to 3.7 have been captured as
real full-screen captures, saved in `Screenshots/` (filenames in the table above) and embedded in the
report. The hand-drawn priority-queue diagram page must still be completed by hand in pen before
printing and uploading.

## Notes

* No STL containers (`std::queue`, `std::deque`, `std::priority_queue`, `std::list`, `std::map`,
  `std::set`, `std::unordered_map`) or pre-built algorithms (`std::sort`, `std::find`, etc.) are used.
* All node memory is dynamically allocated with `new` and released with `delete` (destructors of the
  queue, priority queue and deque free remaining nodes).
