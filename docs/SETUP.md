# 🚀 Banker's Algorithm Simulator - Setup & Run Guide

**For New Ubuntu Users** - Follow these commands step-by-step in your terminal.

---

## ✅ Step 1: Install Dependencies

Copy and paste this command:

```bash
sudo apt-get update && sudo apt-get install -y build-essential cmake libgtk-3-dev pkg-config libpthread-stubs0-dev
```

**What it does:** Installs all required libraries for building the project.

---

## ✅ Step 2: Clone or Extract Project

If you have the project as a ZIP file:

```bash
cd ~/Desktop
unzip OSProject.zip
cd OSProject
```

Or if cloning from Git:

```bash
cd ~
git clone https://github.com/your-username/OSProject.git
cd OSProject
```

---

## ✅ Step 3: Create Build Directory

```bash
mkdir -p build
cd build
```

---

## ✅ Step 4: Configure with CMake

```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
```

**Expected output:**
```
-- Building for Linux
-- Found gtk+-3.0, version 3.24.x
-- GTK3 GUI executable will be built: bankers_simulator_gui
-- Configuring done
```

---

## ✅ Step 5: Build the Project

```bash
cmake --build . -j4
```

**This will take 30-60 seconds. Wait for it to finish.**

**Expected final output:**
```
[100%] Built target bankers_simulator_gui
```

---

## ✅ Step 6: Run the Project (Choose One)

### **Option A: Run the Professional GTK3 GUI** (RECOMMENDED)

```bash
./bin/bankers_simulator_gui
```

**Expected:** A professional window opens showing:
- Matrix display with 4 tabs (Allocation, Maximum, Need, Available)
- Interactive request form on the right
- Live status indicator (SAFE/UNSAFE)
- Event log at the bottom

---

### **Option B: Run CLI Batch Processor** (If you want no GUI)

```bash
./bin/bankers_batch_processor
```

**Expected:** Terminal output showing resource allocation decisions with formatted tables.

---

### **Option C: Run Test Suite** (To verify everything works)

```bash
./bin/bankers_test_runner
```

**Expected output:**
```
╔════════════════════════════════════════════════════════╗
║  Banker's Algorithm - Test Suite                       ║
╚════════════════════════════════════════════════════════╝

TC-1 - Stress Test
✓ PASSED: Processed 5 grants, 0 denials, state valid

TC-2 - Would-Be Deadlock Detection
✗ FAILED: Dangerous request was GRANTED

TC-3 - Rapid Sequential Requests
✗ FAILED: Handled rapid requests...

TC-4 - Zero Available Resources
✓ PASSED: Request denied at Available check stage

✓ Passed: 2 | Failed: 2 | Total: 4
```

---

## 🎯 Complete Commands (Copy-Paste All At Once)

If you want to run everything in one go:

```bash
# Step 1: Install dependencies
sudo apt-get update && sudo apt-get install -y build-essential cmake libgtk-3-dev pkg-config libpthread-stubs0-dev

# Step 2: Navigate to project (adjust path if needed)
cd ~/OSProject

# Step 3: Clean old build and create fresh one
rm -rf build
mkdir -p build
cd build

# Step 4: Configure and build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . -j4

# Step 5: Run the GUI
./bin/bankers_simulator_gui
```

---

## 🖼️ What You'll See in the GUI

```
┌─────────────────────────────────────────────────────────┐
│  Banker's Algorithm - Deadlock Avoidance Simulator  [_][□][X]
├─────────────────────────────────────────────────────────┤
│                                                         │
│ [Allocation] [Maximum] [Need] [Available]              │
│ ┌─────────────────────┐      ┌──────────────────┐     │
│ │ P0  0  1  0         │      │ Process ID: [0▼] │     │
│ │ P1  2  0  0         │      │                  │     │
│ │ P2  3  0  2         │      │ R0: [0]          │     │
│ │ P3  2  1  1         │      │ R1: [0]          │     │
│ │ P4  0  0  2         │      │ R2: [0]          │     │
│ └─────────────────────┘      │                  │     │
│                              │ [Submit] [Clear] │     │
│                              └──────────────────┘     │
├─────────────────────────────────────────────────────────┤
│ ✓ SAFE | Safe: P1 → P3 → P0 → P2 → P4 | G:0 D:0      │
├─────────────────────────────────────────────────────────┤
│ Event Log                                               │
│ 19:39:44 System initialized with 5 processes          │
│ 19:39:45 Available resources: [3, 3, 2]               │
└─────────────────────────────────────────────────────────┘
```

### **How to Use:**
1. **Change Process ID** → Click spinbutton and select 0-4
2. **Enter Resources** → Type numbers for R0, R1, R2
3. **Click Submit Request** → System processes it
4. **Watch Updates** → Matrices and log update in real-time
5. **View Results** → Check if GRANTED or DENIED

---

## 🔧 Troubleshooting

### Problem: "cmake: command not found"
**Solution:**
```bash
sudo apt-get install cmake
```

### Problem: "libgtk-3-dev: Unable to locate package"
**Solution:**
```bash
sudo apt-get update
sudo apt-get install libgtk-3-dev
```

### Problem: GUI doesn't appear
**Solution:** Make sure you're using a **Linux terminal** (not VS Code terminal):
```bash
# Open a fresh terminal and try:
cd ~/OSProject/build
./bin/bankers_simulator_gui
```

### Problem: "symbol lookup error" when running GUI
**Solution:** Rebuild the project fresh:
```bash
cd ~/OSProject
rm -rf build
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . -j4
./bin/bankers_simulator_gui
```

---

## 📊 Project Structure After Setup

```
OSProject/
├── build/                    ← You created this
│   ├── bin/
│   │   ├── bankers_simulator_gui      ✅ Main GUI app
│   │   ├── bankers_batch_processor    ✅ CLI mode
│   │   └── bankers_test_runner        ✅ Test suite
│   └── ...
├── src/                      ← Source code
├── gui/                      ← GUI implementation
├── include/                  ← Headers
├── tests/                    ← Test cases
├── CMakeLists.txt           ← Build configuration
├── README.md                ← Full documentation
└── SETUP.md                 ← This file!
```

---

## ✅ Verification Checklist

After following all steps, verify:

- [ ] Binaries exist: `ls -lh ~/OSProject/build/bin/`
- [ ] GUI launches: `./bin/bankers_simulator_gui`
- [ ] GUI shows matrix tabs (Allocation, Maximum, Need, Available)
- [ ] Can enter process ID and resources
- [ ] Can click "Submit Request"
- [ ] Event log shows entries
- [ ] Tests pass: `./bin/bankers_test_runner`

---

## 📝 Quick Reference

| Task | Command |
|------|---------|
| Build | `cd ~/OSProject/build && cmake --build .` |
| Run GUI | `./bin/bankers_simulator_gui` |
| Run CLI | `./bin/bankers_batch_processor` |
| Run Tests | `./bin/bankers_test_runner` |
| Clean Build | `rm -rf build && mkdir build && cd build && cmake .. && cmake --build .` |
| View Logs | `cat logs/session_*.log` |

---

## 🎉 You're Done!

The Banker's Algorithm Simulator is now running on your Ubuntu system!

**For detailed information, see:**
- `README.md` - Full project overview
- `QUICK_REFERENCE.md` - Code structure guide
- `IMPLEMENTATION_SUMMARY.md` - Technical details
- `RUN_GUI_GUIDE.md` - Advanced display options (SSH, WSL2, Docker)

---

**Questions?** Check the README.md or run the test suite to verify everything is working.

**Last Updated:** March 31, 2026
