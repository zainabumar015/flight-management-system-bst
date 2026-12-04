# Flight Management System
### Data Structures Term Project

## 1. Project Overview

The Flight Management System is a C++ console-based application developed using three major data structures: Binary Search Tree (BST), Max-Heap, and Graph.

The project manages flight records, prioritizes departures, and finds routes between airports.

## 2. Technologies Used

- **Language:** C++
- **IDE:** Visual Studio
- **File Handling:** fstream
- **Data Structures:** BST, Max-Heap, Graph (Adjacency List)
- **Algorithms:** Inorder Traversal, BFS, DFS

## 3. Project Phases

### Phase 1 – Flight Database (BST)

A Binary Search Tree is used to store and manage flight records. Flight ID is the unique key.

**Features:**
- Add, search, and delete flights.
- Display all flights in ascending Flight ID order.
- Search flights by destination.
- Modify flight status.
- Save and load flight records.

**File:** `flights.txt`

### Phase 2 – Departure Priority Queue (Max-Heap)

An array-based Max-Heap manages flights according to their priority scores.

**Priority Calculation:**

| Status | Base Priority |
|---|---:|
| Scheduled | 100 |
| Delayed | 200 |
| Emergency | 300 |

Priority Score = Base Priority + Delay Minutes.

**Features:**
- View next flight.
- Clear flights from the departure queue.
- Declare emergency.
- Update delay minutes.
- Display departure board and heap array.
- Save and load the priority queue.

Clearing a flight removes it from the heap but keeps its record in the BST.

**File:** `priority_flights.txt`

### Phase 3 – Airport Network (Graph)

A directed graph using an adjacency list represents airports and connecting flights.

**Features:**
- Display airport network.
- Find reachable airports using BFS.
- Find the fewest-leg route using BFS.
- Find all possible routes using DFS.
- Calculate route fares.
- Identify the lowest-fare route.

DFS searches routes with a maximum of four flight legs.

## 4. Integration

All three data structures work together:

- **BST:** Main flight database.
- **Max-Heap:** Departure priority management.
- **Graph:** Airport connectivity and route finding.

The graph is built using flights currently present in the departure queue.

## 5. Test Data

The project includes 18 predefined test flights with different airports, airlines, departure times, statuses, and ticket prices.

Select menu option **17** to load the supplied test data. This resets existing data before loading the test flights.

## 6. How to Run

1. Open the project in Microsoft Visual Studio.
2. Create or open a C++ Console Application.
3. Place the source code in `main.cpp`.
4. Build and run the program.

**Input requirements:**
- Time: 24-hour `HH:MM` format.
- Duration: In hours (e.g., `1.75`).
- Delay: Between 0 and 99 minutes.

## 7. Project Files

| File | Purpose |
|---|---|
| `main.cpp` | Main C++ source code |
| `flights.txt` | BST flight records |
| `priority_flights.txt` | Max-Heap flight records |

The text files are automatically created when data is saved.

## 8. Conclusion

This project demonstrates the practical implementation and integration of BST, Max-Heap, and Graph data structures in C++. It provides flight record management, departure prioritization, and airport route finding using fundamental data structure operations and algorithms.

**Project:** Data Structures Term Project  
**Language:** C++  
**Phases:** BST, Max-Heap, Graph (BFS & DFS)