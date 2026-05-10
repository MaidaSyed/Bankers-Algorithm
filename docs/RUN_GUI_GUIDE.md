# 🖥️ How to Run the Banker's Algorithm GUI

## 🎯 Quick Summary

Your GUI binary **IS compiled and working**. You just need to run it on a system with a clean GTK3 environment (not in a snap container).

---

## ✅ Option 1: Native Ubuntu Desktop (RECOMMENDED)

### On a fresh Ubuntu 20.04+ with desktop environment:

```bash
# 1. Copy project to your Ubuntu machine
cd ~/projects
git clone <your-repo>  # or copy files via USB/network
cd OSProject/build

# 2. Run the GUI
./bin/bankers_simulator_gui

# ✨ Window appears!
```

**That's it!** The GUI will launch automatically.

---

## ✅ Option 2: WSL2 with X11 Display

If you're on **Windows with WSL2**:

### Step 1: Install X11 Server on Windows

Download and install **VcXsrv** or **Xming**:
- https://sourceforge.net/projects/vcxsrv/
- Launch it with default settings (allows unauthenticated connections)

### Step 2: Configure WSL2 Display

In WSL2 terminal:

```bash
# Find your Windows IP
export DISPLAY=$(grep -m 1 nameserver /etc/resolv.conf | awk '{print $2}'):0.0
# OR use this fixed value
export DISPLAY=127.0.0.1:0.0

# Verify connection
echo $DISPLAY

# Run the GUI
cd /home/ammad-ahmed/OSProject/build
./bin/bankers_simulator_gui
```

✨ **GUI window appears on Windows desktop!**

### Optional: Make it permanent

Add to `~/.bashrc`:
```bash
export DISPLAY=$(grep -m 1 nameserver /etc/resolv.conf | awk '{print $2}'):0.0
```

---

## ✅ Option 3: SSH with X11 Forwarding

If connecting to a remote Ubuntu server:

### On your local machine (Mac/Linux/Windows with PuTTY):

```bash
# Enable X11 forwarding
ssh -X user@remote-ubuntu-host

# Navigate to project
cd /home/user/OSProject/build

# Run GUI - window appears on YOUR machine!
./bin/bankers_simulator_gui
```

---

## ✅ Option 4: Virtual Display (Xvfb) for Testing

For **headless servers** (no physical display):

```bash
# Install Xvfb
sudo apt-get install xvfb

# Run with virtual display
Xvfb :99 -screen 0 1400x900x24 &
export DISPLAY=:99

# Run the GUI (saves to screenshot)
cd /home/ammad-ahmed/OSProject/build
./bin/bankers_simulator_gui &

# Capture screenshot
import -window root screenshot.png
```

---

## ✅ Option 5: Container with Display Pass-through (Docker)

For reproducible deployment:

```bash
# Run in Docker with X11
docker run -e DISPLAY=$DISPLAY \
  -v /tmp/.X11-unix:/tmp/.X11-unix \
  -it my-bankers-app \
  ./bin/bankers_simulator_gui
```

---

## 🔧 Troubleshooting

### "Cannot open display"
- Make sure `$DISPLAY` is set: `echo $DISPLAY`
- It should show something like `:0` or `:1`

### "No protocol specified"
- Add your user to X11 auth: `xhost +local:`
- Or: `xhost +SI:localuser:$USER`

### GTK theme errors
- Install: `sudo apt-get install gtk-3-examples`
- Or set: `GTK_THEME=Adwaita`

### Slow/blurry GUI
- Normal! GTK over X11 can be slow on networks
- SSH with `-C` for compression: `ssh -CX user@host`

---

## 📊 What You'll See

Once running, the GUI shows:

```
┌─────────────────────────────────────┐
│  Banker's Algorithm Simulator       │
├─────────────────────────────────────┤
│ [Matrices] [Request Form]           │
│ ─────────────────────────────────   │
│ ✓ SAFE  | Safe Seq: P0→P3→P2→P4→P1 │
│ ─────────────────────────────────   │
│ [Event Log - scrollable]            │
└─────────────────────────────────────┘
```

### Interactive:
1. **Change Process ID** → Spinbutton (0-4)
2. **Enter Resources** → Text fields for R0, R1, R2
3. **Click Submit** → Instant decision (GRANTED/DENIED)
4. **Watch Updates** → Matrices, status, log all refresh

---

## 🚀 For Your Project Submission

### Recommended Setup:

1. **Build on Ubuntu:**
   ```bash
   mkdir build && cd build
   cmake -DCMAKE_BUILD_TYPE=Release ..
   cmake --build . -j4
   ```

2. **Run GUI for demo:**
   ```bash
   ./bin/bankers_simulator_gui
   ```

3. **Run tests if needed:**
   ```bash
   ./bin/bankers_test_runner
   ```

4. **CLI mode (no display needed):**
   ```bash
   ./bin/bankers_batch_processor
   ```

---

## 📋 System Requirements

For GUI to work:
- ✅ **GTK3**: Usually pre-installed
- ✅ **X11 or Wayland**: Part of desktop environment
- ✅ **libpthread**: Part of glibc (standard)
- ✅ **Display server**: Runs automatically on desktop

```bash
# Check if you have everything:
which gtk-launch
pkg-config --modversion gtk+-3.0
echo $DISPLAY
```

---

## 💡 Quick Commands

**Start fresh on Ubuntu:**
```bash
# Clone/copy project
cd ~/projects/OSProject/build

# Ensure libraries
sudo apt-get install libgtk-3-dev

# Build
cmake .. && make -j4

# Run
./bin/bankers_simulator_gui
```

**On WSL2 (Windows):**
```bash
# After installing VcXsrv
export DISPLAY=127.0.0.1:0.0
cd /mnt/c/path/to/project/build
./bin/bankers_simulator_gui
```

**Remote server (SSH):**
```bash
ssh -X myserver
cd ~/OSProject/build
./bin/bankers_simulator_gui
```

---

## ✨ Summary

| Setup | Command | Notes |
|-------|---------|-------|
| **Ubuntu Desktop** | `./bin/bankers_simulator_gui` | ✅ Easiest, just works |
| **WSL2 + VcXsrv** | `export DISPLAY=...; ./bin/bankers_simulator_gui` | ✅ Works on Windows |
| **SSH -X** | `ssh -X host; ./bin/bankers_simulator_gui` | ✅ Remote GUI |
| **Docker** | `docker run -e DISPLAY ... ./bin/bankers_simulator_gui` | ✅ Reproducible |
| **Headless** | `Xvfb :99; DISPLAY=:99 ./bin/bankers_simulator_gui` | ⚠️ Screenshot only |

---

**Your GUI is ready! 🎉 Just pick your setup and enjoy the professional interface!**
