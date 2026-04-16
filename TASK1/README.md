# IC253 — DSA Assignment 3 | Task 1: AVL Tree-Based File System Directory

> A self-balancing AVL Tree implementation that simulates a file system directory in C++.  
> Each node stores a **filename** (string) and **file size** (integer), with a custom ordering policy applied across all operations.

---

## Table of Contents

1. [Problem Statement](#problem-statement)
2. [Filename Policy](#filename-policy)
3. [Data Structure](#data-structure)
4. [Operations](#operations)
5. [Time & Space Complexity](#time--space-complexity)
6. [How to Run](#how-to-run)
7. [Test Cases & Output](#test-cases--output)
8. [Project Structure](#project-structure)

---

## Problem Statement

Simulate a file system directory using an AVL Tree. The system must:

- Define and enforce a **filename policy** covering allowed characters, ordering rules, and invalid filename handling
- Support all standard AVL tree operations while printing rotation types whenever rebalancing is triggered
- Display the tree via in-order traversal with balance factors at each node

---

## Filename Policy

### Allowed Characters

| Category | Characters | Priority |
|---|---|---|
| Alphabetic | `A–Z`, `a–z` | 1 (Lowest) |
| Numeric | `0–9` | 2 |
| Special | `_`, `.`, `-` | 3 (Highest) |

Any other character (e.g. `@`, `#`, `$`, space) is **forbidden**.

### Validity Rules

A filename is **valid** if and only if:
- Length is between **1 and 30 characters**
- First and last characters are **not** special (`_`, `.`, `-`)
- No **consecutive special characters** (e.g. `..`, `__`, `.-` are rejected)
- No **forbidden characters** anywhere in the name

### Ordering / Comparison Rule

Filenames are compared **character by character**:

1. If characters differ in **priority class** → higher priority number ranks **higher**
2. If same priority class → higher **ASCII value** ranks higher
3. If all characters match → **longer** filename ranks higher

Higher-ranked filenames go into the **right subtree**.

---

## Data Structure

### TreeNode

```cpp
class TreeNode {
public:
    string fname;    // filename — the BST key
    int    fsize;    // file size in bytes
    int    height;   // height of subtree rooted here
    TreeNode* left;
    TreeNode* right;
};
```

### AVL Rotations

| Case | Trigger | Fix |
|---|---|---|
| **LL** | Parent BF > 1, left child BF ≥ 0 | Single Right Rotation at parent |
| **RR** | Parent BF < −1, right child BF ≤ 0 | Single Left Rotation at parent |
| **LR** | Parent BF > 1, left child BF < 0 | Left Rotation at left child → Right Rotation at parent |
| **RL** | Parent BF < −1, right child BF > 0 | Right Rotation at right child → Left Rotation at parent |

---

## Operations

| Function | Description |
|---|---|
| `validateFileName(name)` | Checks all policy rules; returns true/false |
| `insertNode(size, name)` | Inserts valid file; rejects duplicates/invalid names; prints rotation type on rebalance |
| `deleteNode(name)` | Deletes file by name; rebalances if needed |
| `searchNode(name)` | Returns the TreeNode if found, else `NULL` |
| `findMin()` | Returns file with lowest-priority filename |
| `findMax()` | Returns file with highest-priority filename |
| `display()` | In-order traversal — prints filename, size, and balance factor |

---

## Time & Space Complexity

> `N` = number of nodes in the tree | `L` = length of the filename (≤ 30)

| Operation | Time Complexity | Space Complexity |
|---|---|---|
| `validateFileName()` | O(L) | O(1) |
| `insertNode()` | O(L · log N) | O(log N) |
| `deleteNode()` | O(L · log N) | O(log N) |
| `searchNode()` | O(L · log N) | O(log N) |
| `findMin()` | O(log N) | O(1) |
| `findMax()` | O(log N) | O(1) |
| `display()` | O(N) | O(log N) |
| Single rotation | O(1) | O(1) |

**Overall space:** O(N · L) ≈ O(N) since L ≤ 30 is bounded.

---

## Test Cases & Output

### Test Case 1 — Basic Operations

**Insertions:**
```
node with filename -> fileA inserted successfully
node with filename -> fileB inserted successfully
RR Rotation triggered at Filename -> fileA
node with filename -> fileC inserted successfully
node with filename -> fileD inserted successfully
RR Rotation triggered at Filename -> fileC
node with filename -> fileE inserted successfully
```

**Duplicate & Invalid:**
```
the file name fileC is invalid thus it can't be inserted...   ← duplicate
the file name .badFile is invalid thus it can't be inserted...  ← starts with '.'
the file name bad__file is invalid thus it can't be inserted... ← consecutive '__'
```

**Search:**
```
Found: fileC  Size: 200
ghostFile not found
```

**Min / Max:**
```
Min File: fileA
Max File: fileE
```

**After deleting fileD — In-order Traversal:**
```
filename -> fileA   file size -> 120   balance factor -> 0
filename -> fileB   file size -> 80    balance factor -> 0
filename -> fileC   file size -> 200   balance factor -> 1
filename -> fileE   file size -> 90    balance factor -> 0
```

---

### Test Case 2 — Mixed Priority Filenames

**Insertions:** `alpha`, `Alpha`, `alpha_1`, `alpha-2`, `alpha.3`, `beta1`, `Beta_2`

**Invalid rejections:**
```
_startBad   ← starts with '_'
endBad_     ← ends with '_'
double..dot ← consecutive '..'
bad@name    ← forbidden character '@'
```

**Search:**
```
Found: alpha_1  Size: 150
notPresent not found
```

**Deletions:**
```
alpha        → deleted (two-child node; inorder predecessor used)
notPresent   → not found, deletion skipped
beta1        → deleted successfully
```

---

## How to Run

### Prerequisites

- A C++17-compatible compiler (g++, clang++, MSVC)

### Compile

```bash
g++ -std=c++17 -o task1 TASK1.cpp
```

### Run

```bash
./task1
```

The `main()` function runs two built-in test cases automatically and prints all output to `stdout`.

---

## Project Structure

```
.
├── TASK1.cpp          # Complete implementation and test cases
└── README_TASK1.md    # This file
```

---

> **Course:** IC253 — Data Structures & Algorithms  
> **Author:** Daksh Rathi
