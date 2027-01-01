# C Data Structures

## 1. Overview

A collection of data structures implemented in C11.

## 2. Data Structures

| Data Structure | Element Type | Documentation |
| --- | --- | --- |
| Vector | Generic | [Design](docs/vector.md), [Header](include/vector.h) |
| Singly Linked List | Generic | [Design](docs/slist.md), [Header](include/slist.h) |
| Doubly Linked List | Generic | [Design](docs/dlist.md), [Header](include/dlist.h) |
| Stack | Generic | [Design](docs/stack.md), [Header](include/stack.h) |
| Queue | Generic | [Design](docs/queue.md), [Header](include/queue.h) |
| Deque | Generic | [Design](docs/deque.md), [Header](include/deque.h) |
| Ring Buffer | Generic | [Design](docs/ring_buffer.md), [Header](include/ring_buffer.h) |

## 3. Build and Test

A C11-compatible compiler and GNU Make are required.
Sanitizer builds require a compiler and runtime with support for AddressSanitizer and UndefinedBehaviorSanitizer.

Run the following command from the project root directory:

```sh
make
```

Run the test suite:

```sh
make test
```

Run the test suite with AddressSanitizer and UndefinedBehaviorSanitizer enabled:

```sh
make test-sanitize
```

To remove build artifacts, run:

```sh
make clean
```
