# Google Docs–Style Collaborative Editor (LLD – C++)

This repository demonstrates a **clean Low-Level Design (LLD)** of a **Google Docs–style collaborative text editor**, implemented in **C++**, starting with a **single-threaded baseline** and then extended to a **multi-threaded (thread-safe) version**.

The **design and UML remain unchanged** while moving from single-threaded to multi-threaded code.

---

## 1. Problem Requirements

### Functional Requirements
- Create and manage text documents
- Support editing operations:
  - Insert text
  - Delete text
- Maintain version history
- Support undo
- Multiple users can work on the same document
- Permissions are document-specific (VIEW / COMMENT / EDIT)

### Non-Functional Requirements
- Clean OOP-based LLD
- Extensible design
- Thread-safe (in multithreaded version)
- No UI, no networking
- In-memory persistence only

---

## 2. Core Objects

| Object | Responsibility |
|------|---------------|
| `User` | User identity |
| `Document` | Document interface |
| `TextDocument` | Concrete document |
| `EditOperation` | Abstract edit command |
| `InsertOperation` | Insert text |
| `DeleteOperation` | Delete text |
| `OperationFactory` | Creates edit operations |
| `EditingStrategy` | Applies operations |
| `DocumentEditor` | Orchestrates edits |
| `Version` | Snapshot of document |
| `VersionHistory` | Manages versions |
| `DocumentStorage` | Stores documents |

---

## 3. UML Diagram

![UML Class Diagram](UML-google-docs.png)



## 4. Single-Threaded Design

### Characteristics
- No concurrency
- No `mutex`, `shared_ptr`, or `unique_ptr`
- Plain pointers and stack-based ownership
- Focus on correct object modeling

### Key Points
- `DocumentEditor` applies operations sequentially
- `EditOperation` encapsulates `execute()` / `undo()` logic
- Version history is updated after every edit
- Undo is supported via a stack

---

## 5. Preface: Single-Threaded → Multi-Threaded

- Class relationships remain the same
- UML remains the same
- No new abstractions are introduced

Only the **implementation** changes to support thread safety.

---

## 6. Multi-Threaded Design (Core Section)

### What Changes
- Thread safety is added using mutexes
- Smart pointers are introduced
- State mutation is serialized
- Concurrent requests are allowed

---

## 7. Locks: Where and Why

### `TextDocument`
```cpp
mutex mtx;
```
Protects document content during concurrent edits.

### `VersionHistory`
```cpp
mutex mtx;
```
Ensures version consistency across document snapshots.

### `DocumentEditor`
```cpp
mutex mtx;
```
Protects the undo/redo stack and ensures operations are performed atomically.

### `DocumentStorage`
```cpp
mutex mtx;
```
Synchronizes access to the document registry.

## 8. Smart Pointers

### `shared_ptr`
Used for documents shared across threads.

### `unique_ptr`
Used for edit operations and editing strategies.

## 9. Thread-Safety Rules Applied

* Owner of shared mutable state owns the lock
* Locks are internal, not external
* All state mutations are atomic
* Copies are returned instead of references
* RAII-based locking (`lock_guard`)
* Simple lock granularity to avoid deadlocks

## 10. What Is Not Included

* CRDT / OT
* Distributed systems
* Networking
* UI
* Lock-free algorithms
* OS-level thread scheduling
* Performance optimizations

## 11. Key Takeaways

* LLD focuses on object modeling
* Concurrency focuses on state protection
* Design patterns can be implicit
* Thread safety does not affect UML
