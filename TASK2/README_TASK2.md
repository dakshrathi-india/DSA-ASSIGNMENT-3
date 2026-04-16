# IC253 — DSA Assignment 3 | Task 2: Binary Expression Tree with Auto-Detection

> A Binary Expression Tree implementation in C++ that automatically detects whether a given input expression is in **Infix, Prefix, or Postfix** form, validates it against a defined policy, constructs the tree, evaluates it, and regenerates all three notations.

---

## Table of Contents

1. [Problem Statement](#problem-statement)
2. [Expression Validation Policy](#expression-validation-policy)
3. [Data Structure](#data-structure)
4. [Workflow](#workflow)
5. [Operations](#operations)
6. [Time & Space Complexity](#time--space-complexity)
7. [How to Run](#how-to-run)
8. [Test Cases & Output](#test-cases--output)
9. [Project Structure](#project-structure)

---

## Problem Statement

Build a Binary Expression Tree from an expression string. The program must:

- **Automatically detect** whether the input expression is in Infix, Prefix, or Postfix form
- **Validate** the expression against a defined policy before building the tree
- **Construct** the tree only if the expression passes validation
- **Evaluate** the expression given a variable-to-value mapping
- **Regenerate** all three notation forms from the built tree
- **Count** total, internal, and leaf nodes

---

## Expression Validation Policy

### Allowed Symbols

| Category | Symbols |
|---|---|
| Operators | `+`, `-`, `*`, `/` |
| Operands | Single digit `0–9` or single letter `a–z`, `A–Z` |
| Brackets | `(` and `)` (meaningful only in infix) |
| Spaces | Allowed — stripped before processing |

> **Note:** Multi-digit numbers like `18` are treated as two separate operands `1` and `8`, consistent with the single-character operand policy.

### Validity Rules

An expression is **valid** if and only if:

- It contains no unknown or forbidden characters
- Parentheses are balanced: count of `(` equals count of `)`
- `number of operands − number of operators = 1`
- Expression length is greater than 0 after removing spaces

### Infix-Specific Rules

- An operator cannot appear at the start or end
- No two consecutive operands or two consecutive operators
- An operand cannot be immediately followed by `(`
- `)` cannot be immediately followed by an operand
- `(` cannot be immediately followed by an operator
- `)` cannot be immediately preceded by an operator

### Prefix / Postfix Rules

- No parentheses are allowed
- Scanning must reduce correctly: each operator must combine exactly two already-formed sub-expressions
- After processing the full string, exactly one expression must remain

### Invalid Expression Handling

Invalid expressions are **rejected entirely** with a printed reason:

| Reason | Example |
|---|---|
| Unknown character | `a+b@c` |
| Unbalanced parentheses | `(a+b` |
| Wrong operand/operator count | `a+b+` |
| Undefined variable during evaluation | `a+b` with no value for `b` |
| Division by zero | `a/0` with `a=5` |

---

## Data Structure

### TreeNode

```cpp
class TreeNode {
public:
    char value;       // one operator (+, -, *, /) or one operand (digit or letter)
    TreeNode* left;
    TreeNode* right;
};
```

Each **internal node** stores an operator. Each **leaf node** stores an operand.

### ExpressionTree

```cpp
class ExpressionTree {
private:
    TreeNode* HEAD;   // root of the expression tree
    ...
};
```

---

## Workflow

```
Input Expression String
        │
        ▼
  removeSpace()          ← strip all spaces
        │
        ▼
  validateExpression()   ← check policy rules; reject with reason if invalid
        │
        ▼
  detectFormat()         ← run validInfixExp / validPrefixExp / validPostfixExp
        │
   ┌────┴─────────────┐
 INFIX             PREFIX / POSTFIX
   │                    │
   ▼                    ▼
infixToPostFixExp()   use as-is
   │
   └──────┬────────────┘
          ▼
  buildTreeFromPostFixExp()
  or buildTreeFromPreFixExp()
          │
          ▼
     Expression Tree
          │
    ┌─────┼──────┐
    ▼     ▼      ▼
evaluate toInfix countNodes
         toPrefix
         toPostfix
```

---

## Operations

| Function | Description |
|---|---|
| `removeSpace(input)` | Strips all spaces from the input string before further processing |
| `validateExpression(input)` | Checks all policy rules; prints the reason and returns `false` if invalid |
| `validInfixExp(input)` | Structural validity check for infix form |
| `validPrefixExp(input)` | Structural validity check for prefix form (right-to-left scan) |
| `validPostfixExp(input)` | Structural validity check for postfix form (left-to-right scan) |
| `detectFormat(input)` | Returns `"INFIX EXPRESSION"`, `"PREFIX EXPRESSION"`, `"POSTFIX EXPRESSION"`, or `"UNRECOGNIZED EXPRESSION"` |
| `infixToPostFixExp(input)` | Converts a valid infix expression to postfix using an operator stack and precedence rules |
| `buildTreeFromPostFixExp(input)` | Constructs the tree from a postfix string using a node stack |
| `buildTreeFromPreFixExp(input)` | Constructs the tree from a prefix string by scanning right-to-left |
| `buildTree(input)` | Validates, detects format, optionally converts, and builds the tree |
| `evaluate(varMap)` | Recursively evaluates the tree; handles undefined variables and division by zero |
| `toInfix()` | Returns the fully parenthesised infix representation via in-order traversal |
| `toPrefix()` | Returns the prefix representation via pre-order traversal |
| `toPostfix()` | Returns the postfix representation via post-order traversal |
| `countNodes()` | Prints and returns total nodes, internal nodes, and leaf nodes |

---

## Time & Space Complexity

> `m` = length of the input expression after removing spaces | `h` = height of the built expression tree

| Operation | Time Complexity | Space Complexity | Explanation |
|---|---|---|---|
| `removeSpace()` | O(m) | O(m) | Builds a new space-free string and writes it back |
| `validateExpression()` | O(m) | O(m) | Single scan counting operands, operators, and bracket balance |
| `validInfixExp()` | O(m) | O(1) | One left-to-right pass with adjacency and bracket checks |
| `validPrefixExp()` | O(m) | O(1) | Right-to-left scan maintaining a running operand count |
| `validPostfixExp()` | O(m) | O(1) | Left-to-right scan maintaining a running operand count |
| `detectFormat()` | O(m) | O(m) | Runs a constant number of linear validation passes |
| `infixToPostFixExp()` | O(m) | O(m) | Each character pushed and popped from the operator stack at most once |
| `buildTreeFromPostFixExp()` | O(m) | O(m) | Single left-to-right pass; node stack holds at most O(m) pointers |
| `buildTreeFromPreFixExp()` | O(m) | O(m) | Single right-to-left pass; node stack holds at most O(m) pointers |
| `buildTree()` | O(m) | O(m) | Validation + detection + optional conversion + construction, all linear |
| `evaluate()` | O(m) | O(h) | Visits each node once; extra space is recursion depth |
| `toInfix()` | O(m) | O(h) | Standard recursive in-order traversal |
| `toPrefix()` | O(m) | O(h) | Standard recursive pre-order traversal |
| `toPostfix()` | O(m) | O(h) | Standard recursive post-order traversal |
| `countNodes()` | O(m) | O(h) | Traverses the full tree once to count all node types |

**Overall tree storage:** O(m) since each character of the valid expression maps to at most one node.

---

## How to Run

### Prerequisites

- A C++17-compatible compiler (g++, clang++, MSVC)

### Compile

```bash
g++ -std=c++17 -o task2 TASK2.cpp
```

### Run

```bash
./task2
```

The `main()` function runs four built-in test cases automatically and prints all output to `stdout`.

### Provide Variable Values

Variable mappings are set in `main()` via `std::map<char, double>`:

```cpp
map<char, double> varMap;
varMap['a'] = 7;
varMap['b'] = 4;
tree.evaluate(varMap);
```

---

## Test Cases & Output

### Test Case 1 — Postfix Expression

**Input:** `a2+b*`  
**Variable map:** `a = 7`, `b = 4`

```
EXPRESSION VALIDATION
Expression is VALID

FORMAT DETECTION
Detected Format: POSTFIX EXPRESSION

BUILDING TREE

REPRESENTATIONS
Infix   : (a+2)*b
Prefix  : *+a2b
Postfix : a2+b*

EVALUATION
Evaluated Result: 36

NODE COUNTS
number of internal nodes -> 2
number of leaf nodes -> 3
number of total nodes -> 5
Total Nodes   : 5
Internal Nodes: 2
Leaf Nodes    : 3
```

---

### Test Case 2 — Infix Expression

**Input:** `(a+3)*(b-1)`  
**Variable map:** `a = 5`, `b = 9`

```
EXPRESSION VALIDATION
Expression is VALID

FORMAT DETECTION
Detected Format: INFIX EXPRESSION

BUILDING TREE

REPRESENTATIONS
Infix   : ((a+3)*(b-1))
Prefix  : *+a3-b1
Postfix : a3+b1-*

EVALUATION
Evaluated Result: 64

NODE COUNTS
number of internal nodes -> 3
number of leaf nodes -> 4
number of total nodes -> 7
Total Nodes   : 7
Internal Nodes: 3
Leaf Nodes    : 4
```

---

### Test Case 3 — Postfix Expression

**Input:** `9a-b+`  
**Variable map:** `a = 6`, `b = 2`

```
EXPRESSION VALIDATION
Expression is VALID

FORMAT DETECTION
Detected Format: POSTFIX EXPRESSION

BUILDING TREE

REPRESENTATIONS
Infix   : (9-a)+b
Prefix  : +-9ab
Postfix : 9a-b+

EVALUATION
Evaluated Result: 5

NODE COUNTS
number of internal nodes -> 2
number of leaf nodes -> 3
number of total nodes -> 5
Total Nodes   : 5
Internal Nodes: 2
Leaf Nodes    : 3
```

---

### Test Case 4 — Infix Expression

**Input:** `(7-a)+(b*2)`  
**Variable map:** `a = 4`, `b = 5`

```
EXPRESSION VALIDATION
Expression is VALID

FORMAT DETECTION
Detected Format: INFIX EXPRESSION

BUILDING TREE

REPRESENTATIONS
Infix   : ((7-a)+(b*2))
Prefix  : +-7a*b2
Postfix : 7a-b2*+

EVALUATION
Evaluated Result: 13

NODE COUNTS
number of internal nodes -> 3
number of leaf nodes -> 4
number of total nodes -> 7
Total Nodes   : 7
Internal Nodes: 3
Leaf Nodes    : 4
```

---

## Project Structure

```
.
├── TASK2.cpp          # Complete implementation and test cases
└── README_TASK2.md    # This file
```

---

> **Course:** IC253 — Data Structures & Algorithms  
> **Author:** Daksh Rathi
