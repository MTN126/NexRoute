# NexRoute

### Smart Logistics & Delivery Management System

> **Smarter Deliveries. Optimized Routes. Seamless Tracking.**

NexRoute is a console-based C++ delivery-management and
route-optimization application developed for the **CL2001 -- Data
Structures Lab** semester project at the **National University of
Computer and Emerging Sciences (FAST-NUCES)**.

The system models the core workflow of a courier company: registering
customers and parcels, managing normal and urgent delivery requests,
tracking parcels, maintaining delivery history, and exploring and
optimizing a weighted city road network. Its central objective is to
integrate custom-built data structures and algorithms into one coherent
application.

------------------------------------------------------------------------

## Table of Contents

-   [Project Overview](#project-overview)
-   [Problem Statement](#problem-statement)
-   [Features](#features)
-   [Data Structures](#data-structures)
-   [Algorithms](#algorithms)
-   [Complexity Analysis](#complexity-analysis)
-   [Project Structure](#project-structure)
-   [Requirements](#requirements)
-   [Build and Run](#build-and-run)
-   [Sample Data](#sample-data)
-   [Screenshots](#screenshots)
-   [Team](#team)
-   [Academic Context](#academic-context)

## Project Overview

Courier companies must handle parcels with different delivery priorities
while keeping records searchable and choosing efficient routes between
locations. NexRoute brings these tasks together in a single application.

The application is designed around the following workflow:

1.  Register customers and their parcels.
2.  Submit normal delivery requests to be processed in arrival order.
3.  Submit urgent requests to be selected according to priority.
4.  Search for a parcel using its tracking ID.
5.  update delivery status and review delivery history.
6.  Undo the most recent status-changing operation.
7.  Explore the city road network and determine location reachability.
8.  Calculate a shortest route and generate a minimum spanning delivery
    network.

## Problem Statement

A growing courier company receives routine and urgent delivery requests
throughout the day. Its delivery locations are connected by roads with
different distances or travel costs. Managing these operations manually
makes it difficult to prioritize urgent parcels, retrieve parcel
information quickly, preserve delivery history, determine whether
destinations are reachable, and plan efficient routes.

NexRoute addresses these challenges by applying data structures such as
linked lists, stacks, queues, search trees, heaps, hash tables, and
graphs, together with graph traversal and optimization algorithms.

## Features

### Customer and Parcel Management

-   Register and maintain customer information.
-   Register parcels with tracking ID, customer ID, source, destination,
    weight, priority, and delivery status.
-   Manage records using dynamically allocated memory.
-   Find parcel records through a tracking-ID hash table.

### Delivery Dispatching

-   Process normal delivery requests in first-in, first-out (FIFO)
    order.
-   Schedule urgent deliveries using a heap-based priority mechanism.
-   Resolve equal-priority requests according to arrival order.

### Delivery History and Undo

-   Maintain completed or processed delivery records using a linked
    structure.
-   Record status-changing operations.
-   Undo the most recent operation and restore the parcel's previous
    state.

### Parcel Search

-   Maintain an ordered parcel index using a Binary Search Tree (BST).
-   Provide a balanced AVL-tree index.
-   Compare BST and AVL tree height/structure using a suitable dataset.

### City Network and Route Planning

-   Represent locations as graph vertices and roads as weighted edges.
-   Support adjacency-list and adjacency-matrix representations.
-   Explore the network using Breadth-First Search (BFS) and Depth-First
    Search (DFS).
-   Check whether a destination is reachable from a selected source.
-   Calculate a shortest delivery route between two locations.
-   Generate a Minimum Spanning Tree (MST) to connect delivery locations
    at minimum total cost.

### Integrated Console Interface

The project brings its major operations together through one menu-driven
console application. The final menu wording may vary with the
implementation.

## Data Structures

The project specification requires the following structures to be
implemented by the students rather than replaced by equivalent STL
containers.

  -----------------------------------------------------------------------
  Data structure                      Role in NexRoute
  ----------------------------------- -----------------------------------
  Dynamic records and pointers        Manage customer, parcel, node,
                                      tree, heap, and graph records
                                      dynamically.

  Singly/Doubly/Circular Linked List  Maintain delivery history and other
                                      linked records where required by
                                      the implementation.

  Stack                               Undo the most recent
                                      delivery-status operation.

  Queue                               Process normal delivery requests in
                                      arrival order; also support BFS
                                      traversal.

  Binary Search Tree (BST)            Maintain an ordered parcel-record
                                      index.

  AVL Tree                            Maintain a height-balanced parcel
                                      index for predictable search
                                      performance.

  Heap / Priority Queue               Select urgent deliveries by
                                      priority, preserving arrival order
                                      for ties.

  Hash Table with Probing             Perform fast parcel lookup using
                                      tracking IDs.

  Graph (Adjacency List and Matrix)   Represent city locations and
                                      weighted road connections.
  -----------------------------------------------------------------------

> **Implementation note:** Update this section if the final code uses a
> different linked-list variant or a different arrangement of
> structures. The project specification permits linked lists to be
> applied to delivery history, adjacency lists, or driver-record
> management.

## Algorithms

  -----------------------------------------------------------------------
  Algorithm / operation               Purpose
  ----------------------------------- -----------------------------------
  Hashing with probing                Locate a parcel using its tracking
                                      ID.

  BST operations                      Insert, search, and traverse the
                                      ordered parcel index.

  AVL rotations and balancing         Maintain the balanced parcel index
                                      after updates.

  Heap insertion and removal          Schedule and dispatch urgent
                                      deliveries by priority.

  BFS                                 Traverse the road network level by
                                      level and support reachability
                                      checks.

  DFS                                 Explore the road network
                                      depth-first.

  Shortest-path algorithm             Find a minimum-distance or
                                      minimum-cost route between two
                                      locations.

  Minimum Spanning Tree algorithm     Select a minimum-cost set of roads
                                      connecting the network.

  Stack-based undo                    Reverse the latest supported
                                      status-changing operation.
  -----------------------------------------------------------------------

## Complexity Analysis

Let: - `n` = number of parcel records or elements in a relevant
linear/tree structure. - `V` = number of locations (vertices) in the
road network. - `E` = number of roads (edges) in the road network. - `C`
= number of hash-table slots.

The following are standard expected/worst-case bounds for the specified
structures. Actual costs depend on the implementation, graph
representation, and hash-table load factor.

  ------------------------------------------------------------------------
  Operation                  Typical time complexity Notes
  --------------------- ---------------------------- ---------------------
  Linked-list insertion                       `O(1)` When inserting at a
                                                     known end or position
                                                     with the required
                                                     pointer available;
                                                     searching for a
                                                     position can take
                                                     `O(n)`.

  Linked-list search                          `O(n)` May inspect every
                                                     node.

  Stack push / pop                            `O(1)` With a linked or
                                                     array-based stack
                                                     implementation.

  Queue enqueue /                             `O(1)` With front/rear
  dequeue                                            tracking.

  BST search /             Average `O(log n)`, worst Worst case occurs
  insertion                                   `O(n)` when the tree becomes
                                                     skewed.

  AVL search /                            `O(log n)` Balancing keeps the
  insertion                                          tree height
                                                     logarithmic.

  Heap insertion                          `O(log n)` Restores heap order
                                                     by moving the new
                                                     element upward.

  Heap removal of                         `O(log n)` Restores heap order
  highest priority                                   after removing the
                                                     root.

  Read highest-priority                       `O(1)` The root stores the
  heap element                                       highest-priority
                                                     element.

  Hash-table lookup     Average `O(1)`, worst `O(n)` Depends on collisions
                                                     and probing/load
                                                     factor.

  BFS / DFS                               `O(V + E)` With an
                                                     adjacency-list
                                                     representation.

  BFS / DFS                                  `O(V²)` With an
                                                     adjacency-matrix
                                                     representation.

  Dijkstra shortest               `O((V + E) log V)` Only if implemented
  path                                               with an appropriate
                                                     min-priority queue
                                                     and adjacency list;
                                                     other implementations
                                                     differ.

  Prim's MST                      `O((V + E) log V)` With an adjacency
                                                     list and min-priority
                                                     queue; other
                                                     implementations
                                                     differ.

  Kruskal's MST                         `O(E log E)` With edge sorting and
                                                     an efficient
                                                     disjoint-set
                                                     structure.
  ------------------------------------------------------------------------

## Project Structure

``` text
NexRoute/
├── src/
│   ├── main.cpp
│   ├── Customer/
│   ├── Parcel/
│   ├── LinkedList/
│   ├── Stack/
│   ├── Queue/
│   ├── BST/
│   ├── AVL/
│   ├── Heap/
│   ├── HashTable/
│   └── Graph/
├── data/
│   └── sample-data.txt
├── screenshots/
│   ├── parcel-registration.png
│   ├── priority-dispatch.png
│   ├── parcel-tracking.png
│   └── route-optimization.png
├── README.md
└── .gitignore
```

## Requirements

-   A C++ compiler that supports the C++ standard used by the source
    code.
-   A terminal or command prompt.
-   Git (optional, for cloning and version control).

The project specification requires custom implementations of the
assessed data structures. STL containers such as `vector`, `list`,
`stack`, `queue`, `deque`, `map`, `unordered_map`, `set`, and
`priority_queue` must not replace those required implementations.

## Build and Run

Clone the repository:

``` bash
git clone https://github.com/<>/NexRoute.git
cd NexRoute
```

### Compile

If all implementation files are in one directory, a basic example
command is:

``` bash
g++ -std=c++17 *.cpp -o nexroute
```

If the project uses separate source directories, list the relevant
`.cpp` files or use the build configuration provided by the team. The
command above is a template and may need to be adapted to the actual
file layout and C++ standard.

### Run

On Linux/macOS:

``` bash
./nexroute
```

On Windows (MinGW):

``` bash
nexroute.exe
```

If the application loads an external dataset, place the required data
file at the path expected by the program before running it.

## Sample Data

A useful demonstration dataset should include: - Multiple customers. -
Multiple parcels with different priorities and delivery statuses. -
Normal and urgent delivery requests. - Several city locations. -
Weighted roads that create meaningful BFS/DFS traversals and route
choices.

Example city locations from the project specification:

-   Warehouse
-   City Center
-   University
-   Hospital
-   Airport
-   Railway Station
-   Industrial Area
-   Residential Area

Road weights should be positive values representing distance or delivery
cost. Replace this list with the actual locations and weights in your
submitted dataset.

## Screenshots

 screenshots/
│
├── 01-parcel-registration.png
├── 02-priority-dispatching.png
├── 03-parcel-tracking.png
├── 04-route-optimization.png
├── 05-graph-traversal.png
├── 06-minimum-spanning-tree.png
├── 07-bst-avl-comparison.png
└── 08-undo-operation.png

## Team

**Team size:** 2 students

  Team members        
  ---------------------------------------
  `Muhammad Tabish Nawaz`   
  `Muskan Hussain`

## Academic Context

-   **University:** National University of Computer and Emerging
    Sciences (FAST-NUCES)
-   **Course:** CL2001 -- Data Structures Lab
-   **Project:** NexRoute -- Smart Logistics & Delivery Management
    System
-   **Application type:** Console-based C++
-   **Team size:** 2 students

------------------------------------------------------------------------

*Developed as a semester project for the CL2001 Data Structures Lab.*
