# CS 300 Portfolio – Kayla Milberger

## Project One – Hash Table Runtime and Memory Analysis
This project focused on implementing a hash table to store and retrieve bids from a CSV file efficiently. The primary goal was to analyze how the hash table’s average O(1) search and insert times compared to other data structures, such as vectors or linked lists.  
By using chaining to handle collisions and dynamically allocating memory for each node, the hash table allowed quick lookups with minimal overhead.  
Runtime analysis showed that the hash table had nearly constant-time performance for search and insertion operations, and its memory usage scaled linearly with the number of bids.

---

## Project Two – Binary Search Tree Advising Assistance Program
This project involved designing and coding a binary search tree (BST) to store computer science course information for an advising system at ABC University.  
The program reads data from a CSV file, loads it into a BST, and provides the following functionality:
- Load the data structure from file  
- Print an alphanumeric list of all courses in order  
- Print details and prerequisites for a selected course  
- Exit the program safely  

This project demonstrates how tree-based data structures enable fast searching and sorting, with runtime complexity of O(log n) for inserts and lookups.  

---

## Reflection

**What was the problem you were solving in the projects for this course?**  
The main challenge was efficiently storing and retrieving structured data (bids and courses) from CSV files using appropriate data structures. Both projects required designing algorithms that minimized runtime while keeping the data organized and searchable.  

**How did you approach the problem?**  
The approach was to analyze how different data structures handle insertion, searching, and deletion, then apply the most suitable one for each use case. The hash table was best for fast lookups, while the binary search tree allowed ordered traversal and alphanumeric sorting.  

**How did you overcome any roadblocks?**  
Most challenges were related to file paths and understanding how to handle dynamic memory allocation properly in C++. By testing smaller inputs and adding clear debug messages, errors were easier to isolate and fix.  

**How has your work expanded your approach to software design?**  
This work reinforced the importance of algorithm selection in determining efficiency. It also emphasized writing reusable, well-structured code through functions and modular design.  

**How has your work evolved your programming habits?**  
This project helped develop stronger debugging skills and taught how to structure programs for maintainability and readability. It also improved understanding of how data structures interact with runtime performance, guiding smarter design choices for future programs.  
