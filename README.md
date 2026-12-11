# 🛡️ CyberShield — Cybersecurity Risk Assessment and Prioritization System

A beginner-friendly, console-based **C++** application that demonstrates how **Data Structures and Algorithms (DSA)** can be used to organize cybersecurity risks, classify their priority, manage risk records, and represent dependencies between IT assets. 

> **Educational project.** CyberShield is a DSA demonstration. It is **not** a real vulnerability scanner, an AI or machine-learning system, or a live network security tool. See [Limitations](#-limitations).

---

## 📑 Table of Contents

1. [Overview](#-overview)
2. [Technologies](#-technologies)
3. [Features](#-features)
4. [How Risk Classification Works](#-how-risk-classification-works)
5. [Data Structures Used](#-data-structures-used)
6. [Algorithms](#-algorithms)
7. [Complexity Summary](#-complexity-summary)
8. [Project Structure](#-project-structure)
9. [How to Run](#-how-to-run)
10. [Menu Guide](#-menu-guide)
11. [Sample Execution](#-sample-execution-illustrative)
12. [Limitations](#-limitations)
13. [Future Improvements](#-future-improvements)
14. [Conclusion](#-conclusion)

---

## 📖 Overview

Organizations track many security problems at once, and some are far more urgent than others. CyberShield shows, in a small and readable program, how basic data structures can help manage this:

- **Assets** (servers, software, devices) are stored in an **array**.
- **Risks** are stored dynamically in a **singly linked list**.
- **Deleted risks** can be restored using a **stack**.
- **Pending assessments** are handled in order using a **queue**.
- **Asset relationships** are represented with a **graph**.

The project uses Object-Oriented Programming (classes for assets, risks, nodes, and each data structure) and runs entirely in the console through a numbered menu.

---

## 🧰 Technologies

| Technology | Purpose |
|---|---|
| C++ | Main programming language |
| Code::Blocks IDE | Development environment (with a GNU GCC compiler) |
| Object-Oriented Programming | Classes, encapsulation (private data in the `Risk` class) |
| Data Structures & Algorithms | Array, linked list, stack, queue, graph, linear search, bubble sort |

Only the C++ standard library headers `<iostream>`, `<string>`, and `<cctype>` are used.

---

## ✨ Features

| # | Feature | Menu Option |
|---|---|:---:|
| 1 | Display five predefined university IT assets | 1 |
| 2 | Report a security issue manually; the program classifies it using keyword matching | 2 |
| 3 | Risk levels: **Low, Medium, High, Critical, Needs Review** | 2 |
| 4 | Display all recorded risks | 3 |
| 5 | Search a risk by Risk ID (linear search) | 4 |
| 6 | Sort risks by priority (bubble sort, highest priority first) | 5 |
| 7 | Delete a risk record | 6 |
| 8 | Undo the most recent deletion | 7 |
| 9 | Add a risk ID to a FIFO assessment queue | 8 |
| 10 | Process the next pending assessment in the queue | 9 |
| 11 | Display asset dependencies (graph) | 10 |

### Predefined assets

Each asset has an ID, a name, a type, and an owner.

| ID | Name | Type | Owner |
|:---:|---|---|---|
| 1 | University Database | Server | IT Department |
| 2 | Library Management System | Software | Library Department |
| 3 | Network Router | Network Device | Network Department |
| 4 | Student Records | Database | Admin Department |
| 5 | Computer Lab | Hardware | IT Department |

---

## 🔍 How Risk Classification Works

This program has **one way of creating risks: manual risk reporting** (menu option 2).

1. The user enters an **Asset ID (1–5)**. Any other number is rejected with `Invalid Asset ID.`
2. The user types a short **description** of the security issue.
3. The program converts the description to lowercase and checks it against groups of keywords.
4. It assigns a **risk level**, a numeric **priority**, the **matched keyword**, and a short **reason**.
5. The risk is displayed and added to the linked list with the next Risk ID (starting at 1).

### Keyword groups and priorities

Groups are checked in this order: **Critical, High, Medium, and Low**. The first group containing a usable match determines the risk level. Within each group, keywords are checked in the order shown. For each keyword, the program checks its first occurrence in the description. If that occurrence is considered negated, that keyword is skipped.

| Level | Priority | Keywords checked |
|---|:---:|---|
| **Critical** | 4 | `data breach`, `data stolen`, `stolen data`, `ransomware`, `unauthorized access`, `exposed database`, `account compromised`, `no backup`, `missing backup`, `without backup` |
| **High** | 3 | `weak password`, `weak passwords`, `outdated software`, `unpatched software`, `malware`, `virus infection`, `default password`, `no antivirus`, `security update missing` |
| **Medium** | 2 | `suspicious login`, `failed login`, `slow network`, `frequent disconnection`, `low storage`, `system warning`, `repeated login attempts` |
| **Low** | 1 | `minor issue`, `temporary issue`, `cosmetic problem`, `non critical issue` |
| **Needs Review** | 0 | No reliable keyword match |

Each level also has a fixed **reason** message that is shown with the risk (for example, Critical: *"This issue may seriously affect sensitive data or system availability."*).

### Simple negation check

Before accepting a match, `isNegated()` looks at up to **15 characters before** the keyword. If that text contains `not `, `never `, or `no longer `, the match is ignored and the next keyword is tried.

For example, *"This is not a data breach"* will not be classified as Critical because of `data breach`.

The check only examines the first occurrence of each keyword. If that occurrence is considered negated, the program skips that keyword rather than searching for another occurrence of the same keyword.

### ⚠️ Important

This is **basic keyword matching**, not artificial intelligence and not machine learning. The program does not understand context or meaning. If no keyword matches, the risk is marked **Needs Review** so that a human can look at it.

> The heading **"AUTOMATIC RISK ANALYSIS"** printed by option 2 means that the keyword classification runs automatically on the text the user typed. The program does **not** include predefined sample risks for each asset.

---

## 🧱 Data Structures Used

### 1. Array — Asset Storage

| | |
|---|---|
| **Used for** | Storing the five predefined IT assets (`Asset assets[5]`) |
| **Why** | The number of assets is small and fixed, and an array gives direct access by index |
| **How it works** | Each element is an `Asset` object (id, name, type, owner). Asset ID `n` is stored at index `n - 1` |

### 2. Singly Linked List — Risk Storage

| | |
|---|---|
| **Used for** | Storing risk records (`RiskList` class, built using the `Node` class) |
| **Why** | The number of risks is not known in advance, so a linked list can grow and shrink while the program runs |
| **How it works** | Each `Node` object holds one `Risk` object and a pointer to the next node. Its `data` and `next` members are public so the `RiskList` class can access them. New risks are inserted at the **head** (beginning), so the newest risk appears first. The destructor frees every node when the program ends |

```text
head → [Risk 3] → [Risk 2] → [Risk 1] → NULL
```

### 3. Stack — Undo Deletion (LIFO)

| | |
|---|---|
| **Used for** | Remembering deleted risks (`UndoStack` class) |
| **Why** | Undo must restore the **most recently** deleted risk first, which is Last-In-First-Out behavior |
| **How it works** | An array of 50 `Risk` objects plus a `top` index. `push` stores a copy of the risk being deleted; `pop` returns the most recent one. If the stack is full (50 items), the risk is **not** deleted |

### 4. Queue — Pending Assessments (FIFO)

| | |
|---|---|
| **Used for** | Managing Risk IDs that are waiting to be assessed (`AssessmentQueue` class) |
| **Why** | Assessments should be handled in the order they were requested, which is First-In-First-Out behavior |
| **How it works** | An array of 50 integers with `front`, `rear`, and `count` variables. `enqueue` adds an ID at `rear`; `dequeue` removes an ID from `front`. Both indexes move forward using `% 50`, so the array is used **circularly** and freed space is reused. The queue holds up to 50 IDs |

### 5. Graph — Asset Dependencies (Adjacency Matrix)

| | |
|---|---|
| **Used for** | Representing relationships between assets (`AssetGraph` class) |
| **Why** | Assets depend on each other (for example, a database relies on the network), and a graph models these links naturally |
| **How it works** | A 5×5 matrix `edges[5][5]` holds `1` if two assets are connected and `0` otherwise. Connections are **undirected**, so `addConnection(a, b)` sets both `edges[a][b]` and `edges[b][a]` |

Connections defined in `main()`:

| Asset A | Asset B |
|---|---|
| University Database | Network Router |
| University Database | Student Records |
| Library Management System | Student Records |
| Network Router | Computer Lab |

> The graph is used to **store and display** dependencies. Graph traversal algorithms such as BFS or DFS are not implemented.

---

## ⚙️ Algorithms

### Linear Search — `searchRisk(int id)`

Starts at the head of the linked list and checks each node's Risk ID until a match is found or the list ends. It is used by **Search Risk**, **Delete Risk**, **Add Assessment to Queue**, and **Process Assessment**.

- **Best case:** O(1) — the risk is the first node.
- **Average / worst case:** O(n).

### Bubble Sort — `sortRisks()`

Repeatedly walks through the list and swaps neighboring risks when the left one has a **lower priority** than the right one. A `swapped` flag stops the loop once a full pass makes no swaps. The result is ordered from **highest priority (Critical) to lowest (Needs Review)**.

The sort swaps the data stored in the nodes instead of relinking the nodes themselves. Because it swaps only when the left priority is strictly lower, risks with equal priority keep their relative order.

- **Best case:** O(n) — the list is already sorted, so one pass finds no swaps.
- **Average / worst case:** O(n²).
- **Extra space:** O(1).

### Keyword-Based Risk Classification — `identifyRisk()`

Lowercases the description, then checks the keyword groups from Critical down to Low, skipping matches that appear to be negated (see [How Risk Classification Works](#-how-risk-classification-works)). If nothing matches, the risk is classified as **Needs Review**.

- **Time:** O(L) for a description of length L, because the program checks a fixed set of 30 keywords of limited length. A more detailed estimate for the substring searches is O(K × L × m), where K = 30 keywords and m = the longest keyword length. Since K and m are constants here, this simplifies to O(L).
- **Extra space:** O(L) for the lowercase copy of the text.

---

## ⏱️ Complexity Summary

*n = number of risks in the list, V = number of assets (5 in this project), L = description length.*

| Structure / Algorithm | Operation | Time Complexity | Notes |
|---|---|---|---|
| Array | Access asset by index | O(1) | |
| Array | Display all assets | O(V) | V = 5, so effectively constant |
| Linked List | Add risk (at head) | O(1) | |
| Linked List | Display all risks | O(n) | |
| Linked List | Search by ID | O(1) best, O(n) average/worst | Linear search |
| Linked List | Delete by ID | O(1) best, O(n) average/worst | Must find the node first |
| Linked List | Sort by priority | O(n) best, O(n²) average/worst | Bubble sort |
| Stack | Push / Pop | O(1) | Fixed capacity of 50 |
| Queue | Enqueue / Dequeue | O(1) | Circular array, capacity of 50 |
| Graph (matrix) | Add connection | O(1) | |
| Graph (matrix) | Display all connections | O(V²) | Checks every pair of assets |
| Graph (matrix) | Space | O(V²) | One cell per pair of assets |
| Classification | Classify one description | O(L) | Fixed keyword lists, L = text length |

**Menu operations combined:**

| Menu operation | What it does internally | Overall time |
|---|---|---|
| Delete Risk (6) | 1 search + 1 stack push + 1 list delete | O(n) |
| Undo Deletion (7) | 1 stack pop + 1 insert at head | O(1) |
| Add Assessment to Queue (8) | 1 search + 1 enqueue | O(n) |
| Process Assessment (9) | 1 dequeue + 1 search | O(n) |
| Report a Security Issue (2) | 1 classification + 1 insert at head | O(L) |

**Space:** The linked list uses O(n) memory. The stack and queue are fixed-size arrays (50 items each), so their memory does not change while the program runs. The graph uses O(V²) space.

---

## 📁 Project Structure

```text
CyberShield/
├── main.cpp      # Complete C++ source code (all classes and the menu)
└── README.md     # Project documentation
```

`main.cpp` contains, in order:

| Section | Contents |
|:---:|---|
| 1 | `Asset` class |
| 2 | Keyword helper functions: `makeLower`, `containsKeyword`, `isNegated`, `checkKeywords` |
| 3 | `identifyRisk()` classification function |
| 4 | `Risk` class |
| 5 | `Node` class and `RiskList` class (linked list) |
| 6 | `UndoStack` class (stack) |
| 7 | `AssessmentQueue` class (queue) |
| 8 | `AssetGraph` class (graph) |
| 9 | `main()` with the menu loop |

> Note: `containsKeyword()` is defined in the source file but is not currently called by the program.

> If you add your Code::Blocks project file (`.cbp`) to the repository, list it here as well.

---

## 🚀 How to Run

### Using Code::Blocks (recommended)

1. **Install Code::Blocks** with a GNU GCC compiler. On Windows, download the installer that includes MinGW from the [official Code::Blocks website](https://www.codeblocks.org/downloads/).
2. **Open the project:** Open your CyberShield project in Code::Blocks, or create a new *Console Application* (C++) project and add `main.cpp` to it.
3. **Open the source file** that contains `main()` (`main.cpp`) from the *Projects* panel.
4. **Build and run:** Click **Build and Run** (gear icon with a green arrow), or press **F9**.
5. A console window opens and shows the CyberShield menu. Type a number and press **Enter**.

### Using the command line (optional)

If you already have `g++` installed, the single source file can also be compiled directly:

```bash
g++ main.cpp -o cybershield
```

Run the program using the appropriate command:

```powershell
# Windows PowerShell
.\cybershield.exe
```

```bash
# Linux / macOS
./cybershield
```

---

## 🧭 Menu Guide

```text
========== CYBERSHIELD ==========
1. Display All Assets
2. Report a Security Issue
3. Display All Risks
4. Search Risk
5. Sort Risks
6. Delete Risk
7. Undo Deletion
8. Add Assessment to Queue
9. Process Assessment
10. Display Asset Dependencies
11. Exit
```

| Option | What it does |
|:---:|---|
| **1** | Prints the five predefined assets (ID, name, type, owner) |
| **2** | Asks for an Asset ID (1–5) and an issue description, classifies it, shows the result, and stores it with an automatically increasing Risk ID starting at 1 |
| **3** | Prints every stored risk (newest first, unless the list was sorted), or `No risks available.` |
| **4** | Asks for a Risk ID and searches the list with linear search |
| **5** | Sorts risks from highest to lowest priority, then displays them. With fewer than two risks it prints `Not enough risks to sort.` and then displays the list as it is |
| **6** | Asks for a Risk ID, saves a copy on the undo stack, and removes the risk from the list |
| **7** | Restores the most recently deleted risk. It is added back at the **start** of the list, not at its old position |
| **8** | Adds an existing Risk ID to the end of the assessment queue |
| **9** | Takes the oldest Risk ID from the queue and displays that risk (or reports that it has been deleted) |
| **10** | Prints the asset dependency connections |
| **11** | Exits the program |

---

## 🖥️ Sample Execution (Illustrative)

> **These outputs are illustrative examples written to match the program's code. They were not captured from an actual program run.** Individual examples may represent separate program sessions. Risk IDs depend on how many risks have already been reported in the current session. Exact spacing may differ slightly on your machine.

### Displaying assets (option 1)

```text
Enter your choice: 1

Asset ID: 1
Name: University Database
Type: Server
Owner: IT Department

Asset ID: 2
Name: Library Management System
Type: Software
Owner: Library Department

Asset ID: 3
Name: Network Router
Type: Network Device
Owner: Network Department

Asset ID: 4
Name: Student Records
Type: Database
Owner: Admin Department

Asset ID: 5
Name: Computer Lab
Type: Hardware
Owner: IT Department
```

### Reporting a risk manually (option 2)

```text
Enter your choice: 2

Enter Asset ID (1-5): 1

Describe the security issue: Ransomware detected on the main server

AUTOMATIC RISK ANALYSIS
-----------------------------
Risk ID: 1
Asset ID: 1
Issue: Ransomware detected on the main server
Matched Keyword: ransomware
Risk Level: Critical
Reason: This issue may seriously affect sensitive data or system availability.
-----------------------------

Risk added successfully!
```

Example of a description that matches no keyword:

```text
Enter your choice: 2

Enter Asset ID (1-5): 2

Describe the security issue: The printer makes a strange noise

AUTOMATIC RISK ANALYSIS
-----------------------------
Risk ID: 4
Asset ID: 2
Issue: The printer makes a strange noise
Matched Keyword: No reliable keyword match
Risk Level: Needs Review
Reason: The system could not confidently classify this issue. Manual review is required.
-----------------------------

Risk added successfully!
```

Example of an invalid Asset ID:

```text
Enter your choice: 2

Enter Asset ID (1-5): 9
Invalid Asset ID.
```

### Searching for a risk (option 4)

For this and the next examples, assume three risks were reported:

| Risk ID | Asset ID | Issue typed by the user | Level |
|:---:|:---:|---|---|
| 1 | 1 | Ransomware detected on the main server | Critical |
| 2 | 3 | Frequent disconnection on the router | Medium |
| 3 | 5 | Weak passwords on lab computers | High |

```text
Enter your choice: 4
Enter Risk ID: 2

Risk Found!
-----------------------------
Risk ID: 2
Asset ID: 3
Issue: Frequent disconnection on the router
Matched Keyword: frequent disconnection
Risk Level: Medium
Reason: This issue may affect normal system operation or require investigation.
-----------------------------
```

If the ID does not exist, the program prints `Risk not found.`

### Sorting risks (option 5)

Risks are stored newest first (3, 2, 1). After sorting by priority, the highest priority comes first:

```text
Enter your choice: 5

Risks sorted successfully!

-----------------------------
Risk ID: 1
Asset ID: 1
Issue: Ransomware detected on the main server
Matched Keyword: ransomware
Risk Level: Critical
Reason: This issue may seriously affect sensitive data or system availability.
-----------------------------

-----------------------------
Risk ID: 3
Asset ID: 5
Issue: Weak passwords on lab computers
Matched Keyword: weak password
Risk Level: High
Reason: This issue may create a significant security weakness.
-----------------------------

-----------------------------
Risk ID: 2
Asset ID: 3
Issue: Frequent disconnection on the router
Matched Keyword: frequent disconnection
Risk Level: Medium
Reason: This issue may affect normal system operation or require investigation.
-----------------------------
```

### Deleting and restoring a risk (options 6 and 7)

```text
Enter your choice: 6
Enter Risk ID to delete: 3
Risk deleted successfully.

Enter your choice: 7

Risk added successfully!
Last deleted risk restored.
```

Risk 3 is now back at the **start** of the list. If the undo stack is empty, option 7 prints `Nothing to undo.`

### Managing the assessment queue (options 8 and 9)

```text
Enter your choice: 8
Enter Risk ID: 1
Assessment added to queue.

Enter your choice: 8
Enter Risk ID: 2
Assessment added to queue.

Enter your choice: 9

Processing Risk ID: 1

-----------------------------
Risk ID: 1
Asset ID: 1
Issue: Ransomware detected on the main server
Matched Keyword: ransomware
Risk Level: Critical
Reason: This issue may seriously affect sensitive data or system availability.
-----------------------------
```

Risk 1 was added first, so it is processed first (FIFO). Other messages the queue can produce:

| Situation | Output |
|---|---|
| Option 8 with an ID that is not in the list | `Risk not found.` |
| Option 8 when 50 IDs are already queued | `Queue is full.` |
| Option 9 when the queued risk was deleted | `This risk has been deleted.` |
| Option 9 when the queue is empty | `No pending assessments.` |

### Displaying the asset dependency graph (option 10)

```text
Enter your choice: 10

ASSET DEPENDENCIES
University Database <--> Network Router
University Database <--> Student Records
Library Management System <--> Student Records
Network Router <--> Computer Lab
```

### Exiting (option 11)

```text
Enter your choice: 11

Thank you for using CyberShield!
```

---

## ⚠️ Limitations

- **Manual reporting only.** The program does not include an automatic assessment with predefined sample risks per asset. Every risk comes from text typed by the user in option 2.
- **Keyword-based classification only.** The program does not understand context, spelling mistakes, or synonyms. It only recognizes the phrases in its keyword lists.
- **Simple negation check.** Only the 15 characters before a keyword are checked, and only for `not `, `never `, and `no longer `. Only the first occurrence of each keyword is checked.
- **No real scanning.** The application does not scan real networks, devices, databases, or files.
- **No persistent storage.** All data is kept in memory and is lost when the program exits.
- **Fixed-size stack and queue.** Both use arrays with a capacity of 50. The queue is a circular array, not a dynamic structure.
- **Undo order.** A restored risk is inserted at the start of the list, so it may not return to its original position.
- **Limited input validation.** The Asset ID range (1–5) is checked, but entering letters where a number is expected (for example, at the menu) is not properly handled and may cause incorrect program behavior.
- **Risk display shows the Asset ID only,** not the asset name.
- **Graph is display-only.** Connections are hard-coded in `main()` and cannot be changed from the menu, and no graph traversal is performed.
- **Educational use only.** This is a DSA demonstration project, not a production cybersecurity tool.

---

## 🔮 Future Improvements

- **Automatic assessment** using predefined sample issues per asset, alongside manual reporting.
- **Database integration** (for example, SQLite) for persistent storage.
- **More advanced risk classification** with better text analysis and configurable keyword lists.
- **Real asset monitoring** through authorized and approved integrations.
- **Improved input validation** for all menu and ID inputs.
- **A graphical user interface (GUI).**
- **User authentication and role management.**
- **A more flexible assessment queue** using a dynamic structure (such as a linked list).
- **More graph features**, such as adding connections from the menu and using BFS/DFS to find which assets are affected by a risk.

---

## ✅ Conclusion

CyberShield shows how an array, a singly linked list, a stack, a queue, and a graph can work together in one small program to manage cybersecurity risks. It also demonstrates linear search, bubble sort, and keyword-based classification in a practical, easy-to-follow context.

While it is intentionally simple and not a real security tool, it is a foundation for learning DSA and Object-Oriented Programming in C++, and for building more advanced security applications in the future.

---

## 👤 Author

**Manal Shahzad**

*Built as an educational C++ project to practice Object-Oriented Programming and Data Structures and Algorithms.*
