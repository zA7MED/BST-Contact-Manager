# BST Contact Manager — Project Brief for CV

> **Purpose of this document**: Provide all technical details, features, architecture, and measurable outcomes of this project so that another AI can write a polished "Projects" section for a CV/resume.

---

## 1. Project Overview

| Field | Details |
|---|---|
| **Project Name** | BST Contact Manager |
| **Type** | Desktop Application |
| **Context** | Final project for Data Structures course (2nd-year Computer Science) |
| **Team Size** | 3+ members |
| **Duration** | ~1 week |
| **Language** | C++ |
| **Framework / Toolkit** | Qt (Qt Widgets — QApplication, QMainWindow, QDialog, etc.) |
| **Build System** | qmake / Qt Creator |
| **Core Data Structure** | Binary Search Tree (BST) — custom, template-based implementation |

---

## 2. What the Application Does

A **desktop contact management application** that stores, retrieves, and manipulates contact records (name + phone number) using a **custom-built Binary Search Tree** as the underlying data structure, with a full **graphical user interface** built in Qt.

---

## 3. Features & Functionality

### 3.1 Contact CRUD Operations
| Feature | Description |
|---|---|
| **Add Contact** | Insert a new contact (name + number) into the BST. Rejects duplicate phone numbers with user feedback. |
| **Edit Contact** | Look up a contact by name or number, then modify both fields. Handles BST restructuring (remove old node → insert new node) to maintain tree integrity. |
| **Remove Contact** | Delete a contact by name or by phone number. Supports all 3 BST deletion cases (leaf, one child, two children via in-order successor). |
| **Search Contact** | Look up a contact by name (full-tree traversal) or by number (O(log n) BST search). Displays result in a dialog. |
| **Display All** | In-order traversal to display all contacts sorted by phone number. |
| **Clear All** | Bulk-delete all contacts with a confirmation dialog to prevent accidental data loss. |

### 3.2 Data Persistence
| Feature | Description |
|---|---|
| **Auto-Save** | Contacts are automatically saved to a text file (`contacts.txt`) when the application closes (handled in the BST destructor). |
| **Auto-Load** | Contacts are loaded from the file on application startup. |
| **Import** | Users can import contacts from any `.txt` file on disk via a file dialog. |
| **Export** | Users can export/save contacts to a custom file path via a "Save As" dialog. |
| **File Format** | Pipe-delimited (`Name|Number`), one record per line — simple, human-readable, and parseable. |

### 3.3 User Interface (Qt Widgets)
| Feature | Description |
|---|---|
| **Main Window** | 800×600 window with input fields, action buttons, and a scrollable contact list. |
| **Input Validation** | Empty-field checks with `QMessageBox` warnings; number validation via `QIntValidator`. |
| **Modal Dialogs** | Edit contact uses a custom `QDialog` with a `QFormLayout` for an in-place editing experience. |
| **Search/Remove Dialogs** | `QInputDialog` for quick single-input prompts. |
| **Smart Input Detection** | Automatically detects whether the user entered a name or a number (via `toLongLong()`) and routes to the correct search/remove method. |
| **Keyboard UX** | Pressing Enter in the name field automatically focuses the number field. |
| **Confirmation Guards** | Destructive actions (Clear All) require explicit Yes/No confirmation. |

---

## 4. Technical Architecture

### 4.1 File Structure

| File | Role | Lines of Code |
|---|---|---|
| `BST.h` | Template BST data structure (all logic) | ~279 |
| `MainWindow.h` | GUI class declaration, signal/slot definitions | ~59 |
| `MainWindow.cpp` | GUI implementation, event handlers, I/O logic | ~325 |
| `Main.cpp` | Application entry point | ~11 |
| **Total** | | **~674 lines of C++** |

### 4.2 Data Structure: Generic Template BST

The BST is implemented as a **C++ template class** (`BST<TName, TNumber>`) making it reusable beyond this specific application. Key implementation details:

- **Template-based**: `BST<TName, TNumber>` — can be instantiated with any comparable types. In this project, used as `BST<std::string, std::string>`.
- **Recursive algorithms** for insert, remove, search, print, save, and clear.
- **In-order successor** strategy for deleting nodes with two children (standard BST deletion).
- **Dual-key operations**: Supports both search-by-number (O(log n) — follows BST ordering) and search-by-name (O(n) — full traversal, since the tree is ordered by number, not name).
- **Memory management**: Manual `new`/`delete` with a recursive `clear()` destructor to prevent memory leaks.

### 4.3 Algorithms Implemented

| Algorithm | Where Used | Complexity |
|---|---|---|
| BST Insertion (recursive) | Adding contacts | O(log n) avg, O(n) worst |
| BST Deletion (3 cases + in-order successor) | Removing contacts | O(log n) avg, O(n) worst |
| BST Search by key | Search by number | O(log n) avg, O(n) worst |
| Full-tree traversal (search by name) | Search by name | O(n) |
| In-order traversal (print/display) | Displaying sorted contacts | O(n) |
| In-order traversal (file save) | Persisting data to disk | O(n) |
| File parsing (pipe-delimited) | Loading data from disk | O(n) |

### 4.4 Design Patterns & Principles

- **Separation of Concerns**: BST logic is completely decoupled from the GUI — `BST.h` has zero Qt dependencies and can be used in any C++ project.
- **Template Metaprogramming**: Generic BST class allows type flexibility and reuse.
- **RAII (Resource Acquisition Is Initialization)**: BST destructor auto-saves data and frees memory, preventing data loss and memory leaks.
- **Signal-Slot Architecture**: Qt's signal-slot mechanism for clean event-driven UI wiring.
- **Encapsulation**: Private recursive helpers with clean public API wrappers.

---

## 5. Technology Stack

| Category | Technology |
|---|---|
| Language | C++ |
| GUI Framework | Qt 5/6 (Widgets module) |
| IDE | Qt Creator |
| Build System | qmake |
| Data Persistence | File I/O (fstream — pipe-delimited text format) |
| Platform | Cross-platform (Windows / macOS / Linux) |

---

## 6. Measurable Outcomes & Impact

> Use these bullet points (selectively) for the CV projects section:

- **Engineered a custom generic Binary Search Tree** data structure from scratch using C++ templates, supporting O(log n) average-case insert, delete, and search operations.
- **Built a full-featured desktop GUI** using the Qt Widgets framework with 8 interactive operations (Add, Edit, Remove, Search, Display, Clear, Import, Export).
- **Implemented all 3 BST deletion cases** (leaf node, single child, two children via in-order successor), demonstrating mastery of recursive tree algorithms.
- **Designed a dual-persistence system** with auto-save on exit, auto-load on startup, and user-controlled import/export via native file dialogs.
- **Wrote ~674 lines of C++** across 4 source files with clean separation between data structure logic and GUI layer.
- **Applied RAII principles** to ensure automatic resource cleanup (memory deallocation + data persistence) in the BST destructor.
- **Developed a reusable, type-agnostic BST** template class that can be instantiated with any comparable types — not coupled to the contact management use case.
- **Implemented smart input routing** that automatically detects whether user input is a name or phone number and dispatches to the appropriate O(log n) or O(n) search algorithm.
- **Completed in ~1 week** as a team of 3+ members for a Data Structures course final project.

---

## 7. Key Technical Challenges Solved

1. **BST restructuring on edit**: Editing a contact's phone number (the BST key) requires removing the old node and inserting a new one to preserve BST ordering — not a trivial in-place update.
2. **Search by non-key field**: The tree is ordered by phone number, so searching by name requires a full O(n) traversal — both strategies are implemented.
3. **Console-to-GUI bridge**: The BST `print()` function writes to `std::cout`, but the GUI needs the output in a `QListWidget`. Solved by temporarily redirecting `std::cout` to a `std::stringstream` buffer and parsing the result.
4. **Memory safety**: All dynamically allocated nodes are recursively freed via the destructor's `clear()` method, preventing memory leaks in a manual-memory-management language.

---

## 8. Suggested CV One-Liner

> **BST Contact Manager** — A C++ desktop application with a Qt GUI that manages contacts using a custom-built generic Binary Search Tree, featuring O(log n) search/insert/delete, file-based persistence, and import/export functionality.

---

## 9. Keywords for ATS / Resume Parsing

`C++`, `Qt`, `Qt Widgets`, `Data Structures`, `Binary Search Tree`, `BST`, `Templates`, `Recursion`, `RAII`, `OOP`, `File I/O`, `Desktop Application`, `GUI Development`, `Algorithm Design`, `In-order Traversal`, `Signal-Slot`, `Cross-platform`
