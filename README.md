# Red-Black Tree Implementation in C

## Project Overview

This project implements a **Red-Black Tree** using the C programming language as part of Data Structures and Algorithms (DSA).

A Red-Black Tree is a self-balancing Binary Search Tree (BST) that maintains balance through rotations and recoloring during insertion and deletion operations.

The project provides a menu-driven interface to perform various tree operations.

## Features

- Create a Red-Black Tree.
- Display the tree with node colours.
- Search for an element.
- Find the minimum element.
- Find the maximum element.
- Insert a new node.
- Delete a specific node.
- Delete the minimum element.
- Delete the maximum element.
- Automatic tree balancing using rotations and recoloring.

## Red-Black Tree Properties

A Red-Black Tree follows these five properties:

1. Every node is either RED or BLACK.
2. The root node is always BLACK.
3. All NULL leaves are considered BLACK.
4. A RED node cannot have a RED child.
5. Every path from a node to its descendant NULL leaves contains the same number of BLACK nodes.

These properties ensure that the tree remains approximately balanced.

## Project Structure

```text
Red_Black_Tree/
│
├── rbt.h
├── operations.c
├── main.c
└── README.md
```

### File Description

- **rbt.h** – Contains macros, structures, typedefs and function prototypes.
- **operations.c** – Contains all Red-Black Tree operation and helper function definitions.
- **main.c** – Contains the menu-driven main program.

## Operations Implemented

| Operation | Description |
|---|---|
| Create Tree | Insert multiple elements |
| Display | Display nodes with colours |
| Search | Search for an element |
| Find Maximum | Find the largest element |
| Find Minimum | Find the smallest element |
| Insert | Insert a new element |
| Delete | Delete a specified element |
| Delete Minimum | Remove the smallest element |
| Delete Maximum | Remove the largest element |

## Compilation and Execution

### Compile

```bash
gcc main.c operations.c -o rbt.exe
```

### Execute

```bash
./rbt.exe
```

For Windows PowerShell:

```powershell
.\rbt.exe
```

## Technologies Used

- Programming Language: C
- Data Structures: Red-Black Tree, Binary Search Tree
- Concepts: Dynamic Memory Allocation, Pointers, Recursion, Tree Rotations, Recoloring
- IDE: Visual Studio Code
- Compiler: GCC
- Version Control: Git and GitHub

## Time Complexity

| Operation | Average/Worst-case |
|---|---|
| Search | O(log n) |
| Insertion | O(log n) |
| Deletion | O(log n) |
| Find Minimum | O(log n) |
| Find Maximum | O(log n) |

## Author

**Shreyas Kittur**

Red-Black Tree implementation using C as part of Data Structures and Algorithms practice.

---

⭐ If you find this project useful, feel free to explore and learn from it.
