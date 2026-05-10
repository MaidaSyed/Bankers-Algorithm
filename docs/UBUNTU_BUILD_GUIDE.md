# Ubuntu/WSL Build & Deployment Guide

Complete step-by-step guide for building and running on Ubuntu 20.04+ or Windows WSL2.

## Prerequisites Installation

### Step 1: Update System

```bash
sudo apt-get update && sudo apt-get upgrade -y
```

### Step 2: Install Build Tools

```bash
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    gcc \
    g++ \
    make \
    pkg-config
```

### Step 3: Install GTK3 Development Files

```bash
sudo apt-get install -y \
    libgtk-3-dev \
    libgtk-3-0 \
    gtk-3-examples \
    libpthread-stubs0-dev
```

### Step 4: Verify Installation

```bash
# Check GCC
gcc --version
# Expected: 9.x or 10.x

# Check CMake
cmake --version
# Expected: 3.16.0 or higher

# Check GTK3
pkg-config --modversion gtk+-3.0
# Expected: 3.24.x
```

## Project Setup on Ubuntu

### Step 1: Clone/Copy Project

```bash
# If you have the project files
cd ~/Desktop  # or your preferred location
mkdir -p ~/projects/OSProject
cd ~/projects/OSProject

# Copy all files from Windows to Linux (via USB, WSL shared folder, or Git)
# Ensure the structure is:
# OSProject/
#   ├── src/
#   ├── include/
#   ├── gui/
#   ├── tests/
#   ├── CMakeLists.txt
#   └── README.md
```

### Step 2: Create Build Directory

```bash
cd ~/projects/OSProject
mkdir -p build
cd build
```

### Step 3: Generate Build Files

```bash
cmake -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_C_COMPILER=gcc \
      -DCMAKE_CXX_COMPILER=g++ \
      ..
```

Expected output:
```
-- Configuring done
-- Generating done
-- Build files have been written to: /home/user/projects/OSProject/build
-- Platform: Linux (with GTK3 GUI)
```

### Step 4: Build Project

```bash
# Using CMake
cmake --build . --config Release -j$(nproc)

# Or using Make directly
make -j4
```

Expected time: 30-60 seconds depending on CPU

### Step 5: Verify Build

Check that binaries exist:

```bash
ls -lh bin/

# Should show:
# -rwxr-xr-x bankers_batch_processor
# -rwxr-xr-x bankers_simulator_gui
# -rwxr-xr-x bankers_test_runner
```

## Running Applications

### Test Suite (Minimal)

Runs without GUI:

```bash
cd ~/projects/OSProject/build
./bin/bankers_test_runner
```

Expected output:
```
╔════════════════════════════════════════════════════════╗
║  Banker's Algorithm - Test Suite                       ║
╚════════════════════════════════════════════════════════╝

╔══════════════════════════════════════════════════════╗
║ TC-1 - Stress Test                                   ║
╚══════════════════════════════════════════════════════╝

System initialized: 10 processes, 5 resources
✓ PASSED: Stress test completed successfully
...
```

### Batch Processor

Interactive CLI mode with sample data:

```bash
./bin/bankers_batch_processor
```

Expected output:
```
╔════════════════════════════════════════════════════════════════════╗
║     Banker's Algorithm Deadlock Avoidance Simulator                ║
║                    Batch Processing Mode                           ║
╚════════════════════════════════════════════════════════════════════╝
```

### GUI Application (Linux/X11 only)

```bash
./bin/bankers_simulator_gui
```

Opens the GTK3 window. If running over SSH, use X forwarding:

```bash
ssh -X user@ubuntu_host
cd ~/projects/OSProject/build
./bin/bankers_simulator_gui &
```

### Running Tests with Output

To see detailed output:

```bash
./bin/bankers_test_runner 2>&1 | tee test_results.log
```

## Logging

### File Logs

Logs are written to `logs/` directory:

```bash
ls -lh logs/
```

Example log file content:

```bash
cat logs/session_default_20260331_142533.log

# Output:
2026-03-31 14:25:33.482921 [INFO] BankerSystem | Initialized with 5 processes, 3 resources
2026-03-31 14:25:33.523456 [DEBUG] SafetyAlgorithm | Safety check completed in 45 μs. Result: SAFE
2026-03-31 14:25:34.102345 [INFO] RequestHandler | Request GRANTED for P0
```

### System Logs (Syslog)

Application also logs to system syslog:

```bash
# View all Bankers Simulator logs
grep BankersSimulator /var/log/syslog

# Or tail live
sudo tail -f /var/log/syslog | grep BankersSimulator
```

## Development Workflow

### Making Changes

1. Edit source files in `src/` or `gui/`
2. Rebuild:
   ```bash
   cd build
   cmake --build . -j4
   ```
3. Test immediately:
   ```bash
   ./bin/bankers_test_runner
   ```

### Rebuilding from Scratch

```bash
cd ~/projects/OSProject
rm -rf build
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . -j4
```

### Debugging

Build with debug symbols:

```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make -j4

# Run with GDB
gdb ./bin/bankers_test_runner
```

## Troubleshooting

### Issue: "gtk/gtk.h: No such file or directory"

**Solution**:
```bash
sudo apt-get install libgtk-3-dev
cd build
rm CMakeCache.txt
cmake ..
make clean
make -j4
```

### Issue: "CMake not found"

**Solution**:
```bash
sudo apt-get install cmake
cmake --version
```

### Issue: "Could not find PTHREAD"

**Solution**:
```bash
sudo apt-get install libpthread-stubs0-dev
cd build
cmake ..
make -j4
```

### Issue: GUI window doesn't appear

**Check 1**: Is X11 available?
```bash
echo $DISPLAY
# Should show something like :0 or :10
```

**Check 2**: Run with verbose output:
```bash
./bin/bankers_simulator_gui 2>&1 | head -20
```

**Check 3**: Check logs:
```bash
tail -20 logs/*latest*.log
```

### Issue: Tests fail

**Solution** - Check stderr:
```bash
./bin/bankers_test_runner 2>&1
```

**If still failing** - Check logs:
```bash
cat logs/session_default_*.log | tail -50
```

## Performance Notes

### Build Performance

- **First build**: 60-90 seconds
- **Incremental build**: 5-15 seconds
- **Clean build**: Same as first

### Runtime Performance

- **Safety algorithm** (5 processes, 3 resources): ~45 microseconds
- **Safety algorithm** (10 processes, 5 resources): ~200-300 microseconds
- **GUI startup**: ~2-3 seconds
- **Request processing**: <1 second total

## Advanced: Cross-Compilation

### For Remote Deployment (if different architecture)

```bash
# Install cross-compiler
sudo apt-get install cross-compile-tools-for-arm

# Build for ARM
cmake -DCMAKE_TOOLCHAIN_FILE=arm-toolchain.cmake ..
```

(Only needed for embedded systems; Ubuntu usually targets x86-64)

## Deployment Checklist

- [ ] Build completes without errors
- [ ] `bin/bankers_test_runner` passes all 4 tests
- [ ] `bin/bankers_batch_processor` runs successfully
- [ ] `bin/bankers_simulator_gui` opens window (on X11-capable system)
- [ ] Logs appear in `logs/` directory
- [ ] System logs appear in `/var/log/syslog`
- [ ] All 4 test cases show expected results

## Next Steps

1. **Customize system parameters** in `gui/main.cpp`
2. **Add more test cases** in `tests/test_runner.cpp`
3. **Modify GUI styling** in `gui/main_window.cpp` CSS section
4. **Profile performance** with larger systems

## Contact & Support

For building issues, check:
- `README.md` — General overview
- `CMakeLists.txt` — Build configuration
- Build output — Error messages usually point to missing dependencies

---

**Last Updated**: March 31, 2026  
**Target**: Ubuntu 20.04+, WSL2 with Ubuntu 20.04+
