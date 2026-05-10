# Quick Reference Guide - Codebase Overview

## For Team Members: Pareena, Maida, & Batool

Quick reference to understand and navigate the codebase. Each person can focus on different areas.

---

## Project Structure at a Glance

```
OSProject/
├── include/          # ← All interfaces (.h files)
├── src/              # ← All implementations (.cpp files)
├── gui/              # ← GTK3 interface code
├── tests/            # ← Test cases
├── logs/             # ← Auto-generated at runtime
├── build/            # ← Generated binaries and objects
├── CMakeLists.txt    # ← Build configuration
├── README.md         # ← Main documentation
├── UBUNTU_BUILD_GUIDE.md
└── IMPLEMENTATION_SUMMARY.md
```

---

## Core Modules

### 1. **types.h** (~150 lines)
**What it does**: Defines all shared data types

**Key Types**:
- `ResourceVector` — Array of integers for resources
- `ResourceMatrix` — 2D array for allocation/maximum/need
- `AllocationResult` — Result of a request
- `SystemState` — Snapshot of entire system state
- `LogLevel` — Logging severity levels

**When you need it**: Import in any file that uses the system types

**Example**:
```cpp
#include "types.h"
ResourceVector request = {1, 0, 2};  // 3 resources
AllocationResult result = {...};
```

---

### 2. **banker.h / banker.cpp** (~500 lines)
**What it does**: Core system state management

**Main Class**: `BankerSystem`

**Key Methods**:
- `initialize(allocation, maximum, available)` — Set up system
- `allocateResources(pid, request)` — Give resources to process
- `deallocateResources(pid)` — Release all resources
- `getSystemState()` — Get current state snapshot
- `validate()` — Check if state is logically consistent

**Thread Safety**: All operations are mutex-protected automatically

**Example**:
```cpp
BankerSystem system(5, 3);  // 5 processes, 3 resources
system.initialize(alloc_matrix, max_matrix, avail_vector);
system.allocateResources(0, {1, 0, 2});  // P0 gets 1 unit of R0, 2 of R2
```

---

### 3. **safety_algorithm.h / safety_algorithm.cpp** (~260 lines)
**What it does**: Checks if system is in safe state

**Main Function**: `SafetyAlgorithm::isSafe()`

**Algorithm**:
```
Work = Available
While there exists unfinished process with Need <= Work:
    Work += Allocation[that_process]
    Mark process as finished
    Add to safe_sequence
If all processes finished → SAFE, else → UNSAFE
```

**Time**: O(n² × m) where n=processes, m=resources

**Example**:
```cpp
std::vector<int> safe_seq;
bool is_safe = SafetyAlgorithm::isSafe(system, safe_seq);
// safe_seq = [P0, P3, P2, P1, P4] if safe
```

---

### 4. **request_handler.h / request_handler.cpp** (~420 lines)
**What it does**: Processes resource requests with full validation

**Main Class**: `RequestHandler`

**Flow**:
1. Validate: request ≤ Need[pid]
2. Check: request ≤ Available
3. Tentatively allocate
4. Run safety check
5. If safe: commit, else: rollback

**Key Methods**:
- `processRequest(pid, request)` — Full validation + allocation
- `simulateRequest(pid, request)` — Dry-run without modifying state
- `handleProcessCompletion(pid)` — Release resources

**Example**:
```cpp
RequestHandler handler(system);
auto result = handler.processRequest(0, {1, 0, 2});
if (result.decision == AllocationDecision::GRANTED) {
    std::cout << "P0 got resources!\n";
} else {
    std::cout << "Request denied: " << result.reason << "\n";
}
```

---

### 5. **utils.h / utils.cpp** (~460 lines)
**What it does**: Matrix and vector utility functions

**Vector Operations**:
- `vectorAdd(a, b)` — Element-wise addition
- `vectorSub(a, b)` — Element-wise subtraction
- `vectorLessOrEqual(a, b)` — Check if a[i] <= b[i] for all i

**Matrix Operations**:
- `matrixCopy(m)` — Deep copy
- `matrixAdd(a, b)` — Row-wise addition
- `getMatrixRow(m, i)` — Get row i

**Formatting**:
- `formatVector(v)` — Convert to string: "[1, 2, 3]"
- `formatMatrix(m)` — Pretty-print matrix
- `formatSequence(seq)` — Convert to string: "P0 → P1 → P2"

**Example**:
```cpp
auto result = utils::vectorAdd({1, 2}, {3, 4});  // {4, 6}
std::cout << utils::formatVector(result) << "\n";  // "[4, 6]"
```

---

### 6. **logger.h / logger.cpp** (~410 lines)
**What it does**: Cross-platform logging (file + syslog)

**Main Class**: `Logger` (Singleton)

**Usage**:
```cpp
#include "logger.h"

// Initialize once
LoggerGuard guard("./logs", true, true);

// Use anywhere
logger().info("MyComponent", "This is an info message");
logger().warning("MyComponent", "This is a warning");
logger().error("MyComponent", "This is an error");
```

**Output Locations**:
- **File**: `logs/session_default_YYYYMMDD_HHMMSS.log`
- **Syslog** (Linux only): `/var/log/syslog`

**Log Levels**: DEBUG, INFO, WARNING, ERROR, CRITICAL

---

## GUI Modules (Linux/GTK3 Only)

### 1. **main_window.h / main_window.cpp** (~200 lines)
**What it does**: Main application window and layout

**Layout**:
```
┌─────────────────────────────────┐
│ Top: [Matrices] [Request Form]  │
├─────────────────────────────────┤
│ Middle: [SAFE/UNSAFE Status]    │
├─────────────────────────────────┤
│ Bottom: [Event Log]             │
└─────────────────────────────────┘
```

**Key Methods**:
- `MainWindow(system, handler)` — Initialize
- `refresh()` — Update all displays
- `logMessage(msg)` — Add to log viewer

---

### 2. **matrix_display.h / matrix_display.cpp** (~200 lines)
**What it does**: Displays matrices in tabs

**Features**:
- Tab 1: Allocation matrix
- Tab 2: Maximum matrix
- Tab 3: Need matrix
- Tab 4: Available vector
- Updates in real-time

---

### 3. **request_form.h / request_form.cpp** (~200 lines)
**What it does**: Input form for resource requests

**Input Fields**:
- Process ID (spinner, 0 to n-1)
- Resource entry fields (one per resource type)

**Buttons**:
- Submit Request
- Clear Form

---

### 4. **status_banner.h / status_banner.cpp** (~150 lines)
**What it does**: Shows system safety status

**Displays**:
- ✓ **SAFE** (green) or ✗ **UNSAFE** (red)
- Safe sequence if available: "P0 → P3 → P1 → P2 → P4"
- Statistics: "5 Granted | 2 Denied"

---

### 5. **log_viewer.h / log_viewer.cpp** (~220 lines)
**What it does**: Real-time timestamped event log

**Features**:
- Scrollable text view
- Timestamped entries (microsecond precision)
- Color-coded by severity
- Auto-scroll to latest
- Clear button
- Line limit to prevent memory leak

---

## Test Module

### **test_runner.cpp** (~450 lines)
**What it does**: Runs 4 comprehensive test cases

**Test Cases**:

1. **TC-1: Stress Test**
   - 10 processes × 5 resources
   - High resource allocation
   - Verify system doesn't crash

2. **TC-2: Deadlock Detection**
   - Tries to create deadlock scenario
   - Verify request is denied
   - Verify system remains safe

3. **TC-3: Rapid Requests**
   - 5 requests fired sequentially
   - Test thread safety (mutex protection)
   - Verify state consistency

4. **TC-4: Zero Available**
   - All resources exhausted
   - Try any request
   - Verify immediate denial

**Running**:
```bash
cd build
./bin/bankers_test_runner
```

---

## Build & Execution

### Build (from Windows WSL or Ubuntu)

```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . -j4
```

### Run Test Suite
```bash
./bin/bankers_test_runner
```

### Run Batch Mode (CLI)
```bash
./bin/bankers_batch_processor
```

### Run GUI (Linux only)
```bash
./bin/bankers_simulator_gui
```

---

## Key Design Patterns Used

### 1. **Thread Safety: ScopedLock RAII**
```cpp
{
    BankerSystem::ScopedLock lock(&system);
    // Access matrices safely
    auto alloc = system.getAllocationMatrix();
} // Lock automatically released here
```

### 2. **Singleton: Logger**
```cpp
// Anywhere in the code
logger().info("Component", "message");
// No need to pass logger around
```

### 3. **Builder Pattern: System Initialization**
```cpp
BankerSystem system(5, 3);  // Create
system.initialize(alloc, max, avail);  // Configure
RequestHandler handler(system);  // Wrap
```

### 4. **Strategy Pattern: Request Validation**
Multiple validation steps, each can deny:
- Need check
- Available check
- Safety check

---

## Common Tasks

### Add a New Test Case
1. Add function in `test_runner.cpp`
2. Call it from `main()`
3. Add to test results vector
4. Recompile: `cmake --build .`

### Change System Configuration (GUI)
Edit in `gui/main.cpp`:
```cpp
int num_processes = 5;  // Change this
int num_resources = 3;  // And this
```

### Add More Logging
Use anywhere in code:
```cpp
#include "logger.h"
logger().debug("MyModule", "Debug message");
logger().info("MyModule", "Info message");
logger().warning("MyModule", "Warning message");
```

### Run GUI with Logging
```bash
./bin/bankers_simulator_gui &
tail -f logs/session_default_*.log
```

---

## File Dependencies

```
main (GUI)
    ↓
main_window ──→ [matrix] [form] [banner] [log]
    ↓
request_handler
    ↓
banker, safety_algorithm
    ↓
utils
    ↓
types (definitions)
```

All logging dependencies go through `logger.h`

---

## Performance Notes

- **Safety Check Time**: < 100 microseconds (5P, 3R)
- **Safety Check Time**: < 1 millisecond (10P, 5R)
- **GUI Startup**: ~2-3 seconds
- **Memory Usage**: ~1-2 MB

## Debugging Tips

1. **Check logs**: `tail logs/session_*.log`
2. **Enable verbose GUI**: Run from terminal to see output
3. **Use valgrind** for memory leaks:
   ```bash
   valgrind ./bin/bankers_test_runner
   ```
4. **GDB for step-through debugging**:
   ```bash
   gdb ./bin/bankers_test_runner
   (gdb) run
   (gdb) bt  # backtrace on crash
   ```

---

## Contribution Guidelines

### Before Modifying Core Logic
1. Understand the algorithm in `safety_algorithm.cpp`
2. Check thread safety - uses `BankerSystem::ScopedLock`?
3. Review `request_handler.cpp` flow

### Before Modifying GUI
1. GTK3 knowledge helpful but not required
2. Keep colors/styling professional
3. Test on real Ubuntu if possible

### Before Adding Tests
1. Check edge cases
2. Look at TC-1, TC-2, TC-3, TC-4 as examples
3. Verify assertion messages are clear

### Code Style
- C++17 features OK (optional, unique_ptr, auto)
- Comments for complex algorithm parts
- Use `utils::` for matrix operations
- Use `logger()` for all output

---

## Quick Start for Each Person

### **Pareena**: Core Algorithm Focus
- Study `safety_algorithm.cpp` — Main logic
- Study `request_handler.cpp` — Request flow
- Run `test_runner` to verify behavior
- Files: safety_algorithm.h/cpp, request_handler.h/cpp

### **Maida**: Data Management Focus
- Study `banker.h/cpp` — Matrix management
- Study `utils.h/cpp` — Vector/matrix operations
- Study `types.h` — Understand data structures
- Study `logger.h/cpp` — Logging
- Files: banker.h/cpp, utils.h/cpp, logger.h/cpp

### **Batool**: GUI/Interface Focus
- Study GTK3 basics (tutorials online)
- Study `main_window.cpp` — Layout
- Study each GUI component (matrix, form, banner, log)
- Run `gui/main.cpp` in GUI mode
- Files: gui/*.h, gui/*.cpp

---

## References & Resources

1. **Banker's Algorithm**: See `README.md` "Algorithm Explanation" section
2. **POSIX Threads**: See `banker.h` "Thread Safety" section
3. **GTK3 Basics**: GTK3 documentation online
4. **CMake**: See `CMakeLists.txt` comments

---

**Last Updated**: March 31, 2026  
**For**: CS-2006 Operating Systems Course, Spring 2026
