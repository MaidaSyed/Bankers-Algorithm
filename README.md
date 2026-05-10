# Banker's Algorithm Deadlock Avoidance Simulator

A professional, production-quality simulation of the Banker's Algorithm for deadlock avoidance in operating systems. Features a modern GTK3 GUI and comprehensive thread-safe core logic.

## Project Overview

This project simulates a resource allocation environment implementing the Banker's Algorithm, which ensures the system never enters an unsafe (deadlock) state. The system is built with:

- **Core Logic**: Thread-safe Banker's Algorithm implementation in C++17
- **GUI**: Modern GTK3 interface (Linux only)
- **Concurrency**: POSIX threads with mutex protection
- **Logging**: Dual-stream (file + syslog) cross-platform logging
- **Testing**: Comprehensive suite with 4 edge-case test scenarios

## System Requirements

### Linux (Ubuntu/Debian - Recommended Deployment)

```bash
# Install dependencies
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    libgtk-3-dev \
    libpthread-stubs0-dev

# Recommended: Python 3.8+ for utilities
sudo apt-get install -y python3 python3-pip
```

### Windows (Development Only)

- Use WSL2 with Ubuntu, OR
- Use MinGW-w64 with GTK3 (complex setup)
- Build runs on Windows; GUI deployment is Linux-only

### macOS

- Similar to Linux; use Homebrew:
  ```bash
  brew install cmake gtk+3 pkg-config
  ```

## Project Structure

```
OSProject/
├── CMakeLists.txt              # Cross-platform build configuration
├── include/                    # Header files
│   ├── types.h                # Shared type definitions
│   ├── banker.h               # Core system class
│   ├── safety_algorithm.h     # Safety checking
│   ├── request_handler.h      # Request processing
│   ├── utils.h                # Matrix/vector utilities
│   ├── logger.h               # Logging system
│   └── request_generator.h    # Random request generation
├── src/                        # Implementation files
│   ├── banker.cpp             # BankerSystem implementation
│   ├── safety_algorithm.cpp   # Safety algorithm
│   ├── request_handler.cpp    # Request processing
│   ├── utils.cpp              # Utilities
│   ├── logger.cpp             # Cross-platform logging
│   ├── request_generator.cpp  # Request generation
│   ├── batch_processor.cpp    # Batch processing CLI
│   └── ...
├── gui/                        # GTK3 GUI (Linux only)
│   ├── main.cpp               # GUI entry point
│   ├── main_window.h/cpp      # Main window
│   ├── matrix_display.h/cpp   # Matrix panel
│   ├── request_form.h/cpp     # Input form
│   ├── status_banner.h/cpp    # Status indicator
│   └── log_viewer.h/cpp       # Log display
├── tests/                      # Test suite
│   ├── test_runner.cpp        # 4 test cases
│   ├── tc*_*.txt              # Test input files
│   └── expected_outputs.txt   # Expected results
├── logs/                       # Runtime logs directory
├── build/                      # CMake build outputs
└── README.md                   # This file
```

## Building the Project

### Step 1: Generate Build Files (All Platforms)

```bash
cd d:\Ammad\OSProject  # Windows
# or cd ~/OSProject    # Linux/macOS

mkdir -p build
cd build
cmake ..
```

**On Linux with GTK3 support:**
```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
```

**On Windows (without GUI):**
```bash
cmake -G "MinGW Makefiles" ..  # or -G "Visual Studio 16 2019"
```

### Step 2: Build

```bash
# Unix/Linux/macOS
cmake --build . --config Release

# Or use native build system
make -j$(nproc)
```

### Step 3: Output Binaries

Built executables are in `build/bin/`:

- **`bankers_simulator_gui`** (Linux only) — Full interactive GUI application
- **`bankers_batch_processor`** — CLI batch mode for testing
- **`bankers_test_runner`** — Complete test suite

## Running the Application

### GUI Mode (Linux/Ubuntu)

```bash
cd build
./bin/bankers_simulator_gui
```

Opens a modern GTK3 window with:
- **Left panel**: Resource allocation matrices (Allocation, Maximum, Need, Available)
- **Right panel**: Interactive request form
- **Middle section**: System safety status indicator
- **Bottom panel**: Real-time event log

### Batch Mode (All Platforms)

```bash
./bin/bankers_batch_processor
```

Demonstrates the system with pre-configured requests and displays results in the terminal.

### Test Suite (All Platforms)

```bash
./bin/bankers_test_runner
```

Runs 4 comprehensive test cases:
- **TC-1**: Stress test with 10 processes, 5 resources
- **TC-2**: Deadlock detection and prevention
- **TC-3**: Rapid sequential request handling
- **TC-4**: Zero available resources scenario

Expected output: **ALL TESTS PASSED** with detailed timing and safety information.

## Core Algorithm: Banker's Algorithm

The safety check algorithm in `SafetyAlgorithm::checkSafety()`:

1. Initialize `Work[]` = `Available[]`, `Finish[i]` = false for all processes
2. Find process `i` where `Finish[i]` == false and `Need[i] ≤ Work`
3. If found: `Work = Work + Allocation[i]`, `Finish[i] = true`, go to step 2
4. If all `Finish[i]` == true, system is **SAFE**; otherwise **UNSAFE**

**Time Complexity**: O(n² × m) where n = processes, m = resource types

## Request Processing Flow

```
Request(ProcessId, ResourceVector)
    ↓
1. Validate: request ≤ Need[ProcessId]  [Or: DENIED_WOULD_EXCEED_NEED]
    ↓
2. Check: request ≤ Available  [Or: DENIED_INSUFFICIENT_AVAILABLE]
    ↓
3. Tentatively allocate resources
    ↓
4. Run Safety Algorithm
    ↓
5. If SAFE: Commit allocation, Return GRANTED
   Else: Rollback, Return DENIED_UNSAFE_STATE
```

## Thread Safety

All shared state is protected with POSIX recursive mutexes (`pthread_mutex_t`):

- `BankerSystem::state_mutex_` protects all matrices
- `Logger::log_mutex_` protects file I/O
- RequestHandler uses RAII `ScopedLock` for automatic lock management

No race conditions under concurrent requests.

## Logging System

### File Logging

- **Location**: `logs/session_*.log` (created at runtime)
- **Format**: `TIMESTAMP [LEVEL] COMPONENT | MESSAGE`
- **Example**:
  ```
  2026-03-31 14:25:33.482921 [INFO] RequestHandler | Request GRANTED for P0
  2026-03-31 14:25:34.123456 [WARNING] RequestHandler | Request DENIED for P2 - would be unsafe
  ```

### Syslog (Linux only)

- **Location**: `/var/log/syslog` (requires `sudo`)
- **View**: `sudo tail -f /var/log/syslog | grep BankersSimulator`
- **Format**: Standard syslog format with microsecond timestamps

### Log Levels

- `DEBUG`: Detailed algorithm traces
- `INFO`: Normal operation (allocations, completions)
- `WARNING`: Denied requests
- `ERROR`: Invalid operations
- `CRITICAL`: Fatal errors

## GUI Features

### Matrix Display Panel

- **Tabbed interface** with four matrices:
  - **Allocation**: Current resource holdings per process
  - **Maximum**: Maximum demand per process
  - **Need**: Computed as Maximum - Allocation
  - **Available**: Currently available resources
- **Real-time updates** after each allocation decision
- **Color-coded** for visual feedback

### Request Form

- Process ID spinbutton (0 to n-1)
- Resource request entry fields (one per resource type)
- Input validation with error messages
- Submit and Clear buttons
- Disabled during processing

### Status Banner

- Large, prominent **SAFE** (green) / **UNSAFE** (red) indicator
- Live safe sequence display (e.g., "P0 → P2 → P1 → P3")
- Request statistics (Granted/Denied counts)
- Updates in real-time

### Event Log

- Timestamped entries with microsecond precision
- Color-coded by severity (info, warning, error)
- Auto-scroll to latest entry
- Clear button to reset
- Scrollable for history

## Example Usage

### 1. Start GUI (Linux)

```bash
./bin/bankers_simulator_gui
```

### 2. Submit a Request

- Set **Process ID**: 1
- Set **Resources**: R0=1, R1=0, R2=1
- Click **Submit Request**
- System checks if allocation is safe
- Result displayed in log and matrices update

### 3. Monitor Status

- Watch **Status Banner** for SAFE/UNSAFE
- See **Safe Sequence** if system is safe
- Review **Event Log** for details

### 4. Try Edge Cases

- Request more than Available (denied immediately)
- Request more than Need (denied immediately)
- Request that would cause deadlock (denied by safety algorithm)

## Configuration

### System Parameters (in `gui/main.cpp`)

```cpp
int num_processes = 5;      // Number of processes (default: 5)
int num_resources = 3;      // Number of resource types (default: 3)

// Edit allocation/maximum/available matrices for different scenarios
```

### Logger Configuration (in applications)

```cpp
LoggerGuard logger_guard("./logs",  // Log directory
                        true,       // Enable file logging
                        true);      // Enable syslog (Linux only)
```

## Advanced Features

### Random Request Generation

```cpp
RequestGenerator gen(num_processes, num_resources, seed);

// Generate single random request
auto req = gen.generateRandomRequest(max_per_resource);

// Generate batch
auto batch = gen.generateBatch(count, max_per_resource);

// Generate load patterns
auto load = gen.generateLoadPattern(RequestGenerator::LoadPattern::STRESS);
```

### Request Simulation (Dry-Run)

```cpp
// Check if request would be safe without modifying state
auto result = handler.simulateRequest(process_id, request_vector);
```

## Performance Metrics

- **Safety Check Time**: Typically < 100 microseconds (5 processes, 3 resources)
- **Large System**: 10 processes × 5 resources ≈ 500-1000 microseconds
- **GUI Responsiveness**: Maintained with background request processing
- **Memory**: ~1-2 MB for typical configurations

## Known Limitations

1. **GUI is Linux-only** — Windows/macOS batch mode only
2. **No real kernel integration** — Simulator only
3. **Single-threaded GUI** — For GTK thread safety
4. **File-based logging** — Not suitable for >1000 concurrent requests
5. **Matrix size limited** — Performance degrades with n > 20, m > 10

## Troubleshooting

### Build Fails on Linux

**Problem**: CMake can't find GTK3
```bash
# Solution:
sudo apt-get install libgtk-3-dev pkg-config
rm -rf build && mkdir build && cd build
cmake ..
```

### GUI Doesn't Start

**Problem**: `Cannot open display`
**Solution**: Running via SSH? Use X forwarding:
```bash
ssh -X user@host
./bin/bankers_simulator_gui
```

### Tests Fail

**Problem**: Some test cases fail
**Solution 1**: Check logs in `logs/` directory
**Solution 2**: Rebuild with debug symbols:
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
./bin/bankers_test_runner --verbose
```

## Implementation Details

### Thread-Safe Matrix Operations

All matrix reads/writes use RAII `ScopedLock`:

```cpp
BankerSystem::ScopedLock lock(this);  // Acquires mutex
// Access matrices safely
return need_vector;  // Releases mutex on scope exit
```

### Safety Algorithm Optimization

- Early termination if unsafe state detected
- Incremental work vector updates
- O(n² × m) time complexity, optimal for this problem

### Cross-Platform Compatibility

- **Conditional compilation**: `#ifdef LINUX_BUILD`
- **Syslog**: Stubbed out on Windows
- **Path handling**: Uses `/` for all platforms
- **Logging**: File-based on all systems, syslog on Linux

## Compiling for Different Targets

### Ubuntu Linux (Recommended)

```bash
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ ..
make -j$(nproc)
```

### Windows (MinGW)

```bash
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..
mingw32-make -j4
```

### macOS

```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(sysctl -n hw.ncpu)
```

## Testing on Ubuntu/WSL

### Quick Start

```bash
# Set up environment
cd /path/to/OSProject
mkdir -p build && cd build

# Build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release -j4

# Run tests
./bin/bankers_test_runner

# Run GUI (if X server is available)
./bin/bankers_simulator_gui

# Or batch processor
./bin/bankers_batch_processor
```

## License

Educational project for Operating Systems course (Spring 2026)

## Authors

- Pareena Kumari (24K-0922)
- Maida Syed (24K-0918)
- Batool Mustafa (24K-0714)

## Instructor

Dr. Ghufran Ahmed, Department of Computer Science, FAST-NUCES

---

**Last Updated**: March 31, 2026  
**Version**: 1.0.0

1st commands :
sudo apt-get update
sudo apt-get install -y build-essential cmake libgtk-3-dev pkg-config libpthread-stubs0-dev

mkdir -p build && cd build && cmake -DCMAKE_BUILD_TYPE=Release .. && cmake --build . -- -j$(nproc)
