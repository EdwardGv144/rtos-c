# RTOS-C (Cooperative Scheduler)

A learning project that simulates RTOS-like concepts in pure C.  
Implements a **cooperative task scheduler** with periodic tasks and simple context passing.

---

## Features
- Define tasks with setup, step, and teardown functions
- Cooperative scheduler with millisecond tick
- Demonstration of producer/consumer tasks
- Pure C11, no OS threads required

---

## Build & Run
### Requirements
- CMake 3.20+
- C compiler (tested with MSVC on Windows)

### Build
```bash
cmake -S . -B build -G "NMake Makefiles"
cmake --build build

## Project Structure
include/rtos/   # Public headers (task, scheduler)
src/            # Implementation + demo
tests/          # (planned) unit tests
CMakeLists.txt  # Build configuration
