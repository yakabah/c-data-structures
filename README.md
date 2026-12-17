# C Data Structures

## 1. Overview

A collection of data structures implemented in C11.

## 2. Data Structures

| Data Structure | Element Type | Documentation |
| --- | --- | --- |
| Vector | Generic | [Design](docs/vector.md), [Header](include/vector.h) |
| Singly Linked List | `int` | [Design](docs/slist.md), [Header](include/slist.h) |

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
ASAN_OPTIONS=detect_leaks=1 make SANITIZE=1 test
```

To remove build artifacts, run:
```sh
make clean
```
