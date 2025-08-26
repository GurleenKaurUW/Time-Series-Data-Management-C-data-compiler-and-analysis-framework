# Time-Series-Data-Management-C-data-compiler-and-analysis-framework
Developed a C++ data compiler and analysis framework using linked lists, binary search trees, and graph structures to manage large-scale time series data across multiple countries. Implemented compiler-style command execution (FIND, DELETE, LIMITS, ADJACENT) for efficient querying, achieving optimized performance and scalable data handling.

# TimeSeries Data Compiler & Analysis Framework

## Overview
This project implements a **multi-structured C++ data management system** designed to store, analyze, and query large sets of time-series data across multiple countries. The system combines **linked lists, binary search trees (BST), and graph structures** to enable efficient data storage, retrieval, and relationship analysis.

---

## Key Features
- **Dynamic Data Storage** – Uses linked lists to store variable-sized time series for each country.
- **Efficient Country Search** – Utilizes a binary search tree (`TimeSeriesTree`) to quickly locate countries based on mean values of their time series.
- **Graph-Based Relationships** – Represents relationships between countries using graph edges and nodes for adjacency and path analysis.
- **Compiler-Like Command Processing** – Supports a set of commands (`ADD`, `UPDATE`, `FIND`, `DELETE`, `LIMITS`, `ADJACENT`, etc.) to manipulate and query data in a way similar to running compiler commands.

---

## Class Design

### **1. TimeSeriesNode**
- Represents a single node in a linked list.
- Stores a pointer to a `TimeSeries` object and a pointer to the next node.

### **2. TimeSeries**
- Stores a country's time series with:
  - A series name and code.
  - Dynamically allocated arrays for years and data.
- Supports adding, updating, and resizing time series.

### **3. Country**
- Represents a country with:
  - A linked list of multiple `TimeSeries` objects.
  - Methods for adding, finding, updating, and deleting time series.

### **4. DataOrganizer**
- Maintains an array of pointers to `Country` objects.
- Facilitates:
  - Loading large datasets.
  - Listing and searching across all stored countries.

### **5. TreeNode**
- Node for a **binary search tree (BST)** that stores countries based on mean values of their time series.
- Stores:
  - A fixed-size array (512) of country names.
  - Min and max mean values.
  - Pointers to left and right child nodes.

### **6. TimeSeriesTree**
- Implements the BST logic to:
  - Build a tree based on country time series mean values.
  - Perform recursive searches and queries like `FIND`, `DELETE`, and `LIMITS`.

### **7. GraphNode, GraphEdge, Relationship**
- **GraphNode** – Represents a country node in the graph.
- **GraphEdge** – Represents an undirected edge between countries, storing sets of `Relationship` objects.
- **Relationship** – Encapsulates comparisons between two countries based on series codes and thresholds.

### **8. Graph**
- Stores country adjacency and relationships.
- Implements functions to:
  - Add nodes and edges.
  - Check adjacency.
  - Find paths between countries.
  - Retrieve all relationships.

---

## Alternatives & Justification
- **Linked List in Country** – Chosen for dynamic memory allocation and flexible insertion/deletion.
- **Binary Search Tree** – Enables O(log N) search for mean-based queries.
- **Fixed-Size Array in TreeNode** – Simplifies memory management and ensures predictable allocation.
- **Graph Representation** – Chosen for intuitive relationship mapping, using STL containers for fast lookups.

---

## Runtime Analysis
- **ADJACENT Command** – Worst-case runtime: **O(E)** (where E = number of edges).
- **Proof** – Requires scanning all edges in a `vector`, making runtime proportional to total edges.

---

## Technologies
- **Language**: C++17
- **Libraries**: STL (`vector`, `unordered_map`, `set`)
- **Paradigms**: Object-Oriented Design, Dynamic Memory Management

---

## Example Resume Line
> Designed and implemented a C++ data management system combining linked lists, binary search trees, and graph structures to efficiently store and query large-scale time series data. Developed compiler-style command processing to execute complex data queries in near real-time.

---

## Future Enhancements
- Add persistence with file-based I/O or database integration.
- Implement caching for repeated queries.
- Introduce parallel processing for large-scale datasets.

---

## How to Run
```bash
g++ -std=c++17 *.cpp -o timeseries_compiler
./timeseries_compiler input.txt
