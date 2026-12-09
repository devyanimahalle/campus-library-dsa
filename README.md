# Campus Library Book Catalog & Issue Desk

A terminal-based Data Structures & Algorithms (DSA) project implemented in C that demonstrates how non-linear and linear data structures coordinate to manage dynamic records without relying on Hash Maps.

## Core Data Structures & Implementation

This project combines three foundational data structures—each selected for specific time-complexity and pointer-manipulation advantages:

### 1. Binary Search Tree (BST) — Book Catalog
* **Purpose:** Stores and organizes the library's book inventory keyed by a unique integer `bookID`.
* **Node Structure (`BookNode`):** Each node holds book metadata (`bookID`, `title`, `author`, `availableCopies`), left/right child pointers (`*left`, `*right`), and embedded queue pointers (`*waitFront`, `*waitRear`) for its reservation waitlist.
* **DSA Concepts Applied:**
  * **Recursive Insertion (`insertBook`):** Places new books in the left subtree (`id < root->bookID`) or right subtree (`id > root->bookID`), or increments `availableCopies` if the ID already exists.
  * **Binary Search Lookup (`searchBook`):** Locates a book record in **$O(\log n)$** average time by halving the search space at each tree level.
  * **In-Order Traversal (`displayCatalog`):** Recursively visits `Left -> Root -> Right` to output the entire catalog in ascending sorted order of `bookID` in **$O(n)$** time without an extra sorting step.

### 2. Queue (FIFO) — Book Reservation Waitlist
* **Purpose:** Manages student reservations fairly on a First-In, First-Out basis whenever all copies of a specific book are checked out (`availableCopies == 0`).
* **Node Structure (`WaitNode`):** A dynamically allocated singly linked node storing `rollNo`, `studentName`, and a `*next` pointer, attached directly to each `BookNode` using `waitFront` and `waitRear` pointers.
* **DSA Concepts Applied:**
  * **Enqueue at Rear (`enqueueWaitlist`):** Appends a requesting student to `waitRear` in **$O(1)$** time when no copies are available.
  * **Dequeue from Front (`dequeueWaitlist`):** Removes the longest-waiting student from `waitFront` in **$O(1)$** time when a copy is returned, immediately transferring the book to that student instead of returning it to the shelf.

### 3. Singly Linked List — Active Issued Books Log
* **Purpose:** Maintains a dynamic log of all books currently checked out across the campus.
* **Node Structure (`IssuedNode`):** Stores `rollNo`, `studentName`, `bookID`, `bookTitle`, and a `*next` pointer linking active borrow records.
* **DSA Concepts Applied:**
  * **Head Insertion (`addIssuedRecord`):** Prepends a new checkout record at `*head` in **$O(1)$** time whenever a book is issued directly or via waitlist dequeue.
  * **Traversal & Conditional Deletion (`removeIssuedRecord`):** Traverses the list using `curr` and `prev` pointers to locate the matching `(rollNo, bookID)` node, unlinks it, and calls `free()` to prevent memory leaks in **$O(n)$** time.

## Project Structure

```text
campus-library-dsa/
├── library.h      # Struct definitions (BookNode, WaitNode, IssuedNode) and function prototypes
├── library.c      # BST, Queue, and Linked List operations + combined issue/return workflows
├── main.c         # Menu-driven terminal interface and pre-loaded sample BST nodes
├── .gitignore     # Excludes compiled binaries (*.exe, library) and local IDE settings
└── README.md      # Project documentation
```

## How to Run Locally

### Prerequisites
* **GCC** C compiler (MinGW-w64 on Windows, or `gcc` via `build-essential` / Xcode Command Line Tools on Linux, WSL, or macOS).

### 1. Clone the Repository
```bash
git clone <your-repository-url>
cd campus-library-dsa
```

### 2. Compile and Run on Windows (Command Prompt / PowerShell)
```bash
gcc main.c library.c -o library.exe
.\library.exe
```

### 3. Compile and Run on Linux / WSL / macOS
```bash
gcc main.c library.c -o library
./library
```

*(Note: Recompilation is only required if you modify `.c` or `.h` source files. Otherwise, you can run `.\library.exe` or `./library` directly.)*

## Pre-Loaded Sample Data

To allow immediate testing of tree traversals, lookups, and waitlist transitions upon startup, `main.c` initializes the BST with three nodes:

| Book ID (BST Key) | Title | Author | Initial Copies |
| :---: | :--- | :--- | :---: |
| `105` *(Root)* | Data Structures Using C | Reema Thareja | 2 |
| `102` *(Left Child)* | Operating System Concepts | Silberschatz | 1 |
| `110` *(Right Child)* | Clean Code | Robert C. Martin | 1 |