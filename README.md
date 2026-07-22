# BST Contact Manager

A high-performance C++ desktop application for managing contact records using a custom, templated Binary Search Tree (BST) and a responsive GUI built with Qt Widgets.

---

## Overview

BST Contact Manager is designed to showcase core data structure engineering, dynamic memory management, algorithmic complexity optimization, and modern desktop application design. By leveraging a custom C++ template Binary Search Tree (`BST<TName, TNumber>`), the application decouples data structures from GUI logic, ensuring high efficiency, memory safety via RAII principles, and cross-platform compatibility.

---

## Key Features

- **Contact Management (CRUD)**: Insert new contacts, look up records, modify existing contacts, and remove contacts seamlessly.
- **Dual-Field Search**: Supports search by phone number with O(log n) average complexity and search by name via full tree traversal.
- **Smart Input Detection**: Automatically identifies whether an input query is numeric (phone number) or alphabetical (contact name) and routes execution to the corresponding search strategy.
- **Dynamic Tree Restructuring**: When editing a contact's phone number (the primary BST key), the application removes the existing node and re-inserts the updated contact to preserve tree ordering invariants.
- **Persistent Data Storage**: Automatic startup loading and shutdown saving using pipe-delimited text formatting (`Name|Number`), supplemented by manual Import and Export dialogs.
- **Interactive Qt GUI**: Features input validation, modal dialogs for contact editing, destructive action safeguards (Clear All confirmation), and custom stream buffering for in-order tree rendering.

---

## Technical Architecture

### Component Decoupled Design

The architecture cleanly isolates data structure logic from user interface handlers:

- **Core Data Structure Layer (`include/BST.h`)**: A standalone, header-only, generic C++ template class. It has zero dependencies on Qt libraries and can be embedded directly into any modern C++ software stack.
- **User Interface Layer (`include/MainWindow.h`, `src/MainWindow.cpp`)**: Manages event loops, widget layout configurations, user input validation, dialog displays, and file dialog interactions using Qt Widgets.
- **Application Core (`src/Main.cpp`)**: Application entry point initializing `QApplication` and launching the primary event loop.

### Core Data Structure & Algorithms

The fundamental data structure is a generic C++ template class `BST<TName, TNumber>`. Key algorithm implementations include:

1. **Recursive Insertion**: Rejects duplicate primary keys (phone numbers) to maintain uniqueness while preserving balanced subtree invariants.
2. **Three-Case Node Deletion**: Handles removal of leaf nodes, single-child nodes, and dual-child nodes using the in-order successor (minimum key of the right subtree) strategy.
3. **In-Order Traversal**: Provides sorted output generation by iterating through contact records ordered by phone number.
4. **Stream Redirection Engine**: Intercepts `std::cout` outputs via `std::stringstream` buffers to populate GUI display widgets without modifying core tree code.

---

## Time & Space Complexity Analysis

| Operation | Strategy | Average Time | Worst Time | Space Complexity |
|---|---|---|---|---|
| Search by Number | BST Key Lookup | O(log n) | O(n) | O(log n) stack |
| Search by Name | Pre-order / In-order Traversal | O(n) | O(n) | O(n) stack |
| Insertion | BST Ordering Placement | O(log n) | O(n) | O(log n) stack |
| Deletion | In-Order Successor Swap | O(log n) | O(n) | O(log n) stack |
| Sorted Display | In-Order Traversal | O(n) | O(n) | O(n) |
| File Save / Load | Sequential Parsing | O(n) | O(n) | O(n) |

---

## Directory Structure

```text
.
├── BST_Contact_Manager.pro   # Qt qmake project build file
├── README.md                 # Project documentation
├── include/                  # C++ Header files
│   ├── BST.h                 # Generic C++ Template Binary Search Tree
│   └── MainWindow.h          # Qt Main Window declaration & slots
├── src/                      # C++ Source implementations
│   ├── Main.cpp              # Application entry point
│   └── MainWindow.cpp        # Qt Main Window logic & layout wiring
└── docs/                     # Design documentation & test specifications
    ├── Data_Structures_Project_Details.md
    └── Test Cases.docx
```

---

## Getting Started

### Prerequisites

- **C++ Compiler**: GCC, Clang, or MSVC supporting C++17 or later.
- **Qt Framework**: Qt 5.15+ or Qt 6.x (Widgets module required).
- **Build System**: `qmake` or Qt Creator IDE.

### Building & Running

#### Using Qt Creator (Recommended)
1. Launch **Qt Creator**.
2. Open the project file: `BST_Contact_Manager.pro`.
3. Configure your kit (e.g., Desktop Qt 6.x GCC/Clang/MSVC).
4. Build and Run the project (`Ctrl+R` / `Cmd+R`).

#### Using Command Line (Linux / macOS / Windows Terminal)
```bash
# Clone repository
git clone https://github.com/your-username/BST-Contact-Manager.git
cd BST-Contact-Manager

# Generate Makefile via qmake
qmake BST_Contact_Manager.pro

# Compile source files
make -j$(nproc)

# Run application executable
./BST_Contact_Manager
```

---

## File Format Specification

Contact records are persisted in pipe-delimited text format:

```text
Alice Smith|1001
Bob Johnson|1002
Charlie Brown|1003
```

This format ensures low parsing overhead and human readability.

---

## Technical Highlights & Engineering Design

- **Resource Acquisition Is Initialization (RAII)**: The destructor of `BST` automatically invokes recursive tree deallocation (`clear()`) to eliminate memory leaks, alongside invoking `saveFile()` to ensure zero data loss.
- **Decoupled Architecture**: Header-only template implementation permits easy reuse in non-GUI C++ environments.
- **Safe Type Conversion**: Numeric input verification guards prevent runtime exceptions during string-to-integer conversion.

---

## License

Distributed under the MIT License. See `LICENSE` for more details.
