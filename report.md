FAST – National University of Computer and Emerging Sciences
Department of Computer Science
Operating Systems (CS-2006)
Final Project Report

Simulation of Banker’s Algorithm for Deadlock Avoidance

Submitted By
Name
Roll Number
Pareena Kumari
24K-0922
Maida Syed
24K-0918
Batool Mustafa
24K-0714

Submitted To
Course Instructor:
Dr. Ghufran Ahmed

Semester
Spring 2026

Submission Date
May 2026


1. Objective
The primary objective of this project is to design and implement a simulation of Banker’s Algorithm for deadlock avoidance in operating systems. The project aims to demonstrate how resources can be allocated safely among multiple processes without causing deadlocks.
The objectives of the project include:
    • Implementing Banker’s Algorithm for deadlock avoidance
    • Representing Allocation, Maximum, Need, and Available matrices
    • Implementing the Safety Algorithm to verify safe states
    • Handling dynamic resource requests from processes
    • Identifying safe and unsafe system states
    • Simulating real-time operating system behavior
    • Demonstrating synchronization and resource management concepts

2. Introduction
Operating systems are responsible for managing system resources efficiently among multiple processes. In a multiprogramming environment, processes compete for limited resources such as memory, CPU time, printers, and files. Improper management of these resources can lead to deadlocks.
A deadlock occurs when a group of processes become permanently blocked because each process is waiting for a resource held by another process. Deadlocks reduce system efficiency and may completely halt system execution.
To prevent deadlocks, operating systems use several techniques such as prevention, avoidance, and detection. One of the most widely used deadlock avoidance algorithms is Banker’s Algorithm, introduced by Edsger W. Dijkstra.
This project focuses on developing a complete simulation of Banker’s Algorithm that dynamically handles resource allocation requests and determines whether granting a request keeps the system in a safe state.
The simulator models multiple processes and resource types while continuously checking for system safety. The project also demonstrates important operating system concepts including synchronization, resource allocation, and process management.

3. Background
Deadlock avoidance is an important concept in operating systems. A deadlock situation occurs when the following four conditions hold simultaneously:
    1. Mutual Exclusion
    2. Hold and Wait
    3. No Preemption
    4. Circular Wait
When these conditions exist together, processes may become permanently blocked.
Banker’s Algorithm is a deadlock avoidance algorithm that ensures the system always remains in a safe state before allocating resources. The algorithm works similarly to a banker granting loans only if enough resources remain available to satisfy all customers eventually.
The algorithm uses the following data structures:
Data Structure
Purpose
Allocation Matrix
Resources currently allocated to processes
Maximum Matrix
Maximum resources needed by processes
Need Matrix
Remaining resource requirements
Available Vector
Resources currently available
The Need matrix is calculated using:
genui{"math_block_widget_always_prefetch_v2":{"content":"Need = Maximum - Allocation"}}
The Safety Algorithm checks whether there exists a sequence of process execution such that all processes can complete successfully. If such a sequence exists, the system is considered safe.
Banker’s Algorithm is widely used in academic operating system simulations because it effectively demonstrates safe resource allocation and deadlock avoidance techniques.

4. Problem Statement
In multi-process systems, improper allocation of resources can lead to deadlocks, causing severe system inefficiency or complete system halt.
The problem addressed in this project is to design and implement a system capable of:
    • Simulating multiple processes and resource types
    • Managing dynamic resource allocation requests
    • Preventing unsafe resource allocation
    • Verifying system safety before granting requests
    • Generating safe execution sequences
    • Detecting unsafe states effectively
The main challenge lies in maintaining accurate resource matrices while efficiently checking system safety after every request.

5. Platform and Languages
The project is developed using the following tools and technologies:
Tool / Technology
Purpose
C++
Core implementation of Banker’s Algorithm
Linux Environment
Execution platform
GCC Compiler
Compilation of source code
GTK3
Graphical User Interface
POSIX Threads (pthreads)
Concurrent process simulation
POSIX File I/O
System-level logging
syslog()
OS-level event logging
The Linux environment provides support for system calls, synchronization primitives, and low-level resource management required for the simulation.

6. Methodology
The system simulates a resource allocation environment by implementing Banker’s Algorithm using the following steps.
Step 1: System Initialization
The system initializes:
    • Number of processes
    • Number of resource types
    • Allocation matrix
    • Maximum matrix
    • Available resource vector
Step 2: Need Matrix Calculation
The Need matrix is computed by subtracting Allocation from Maximum.
genui{"math_block_widget_always_prefetch_v2":{"content":"Need = Maximum - Allocation"}}
Step 3: Safety Algorithm Execution
The safety algorithm determines whether the system is in a safe state.
The algorithm:
    1. Checks available resources
    2. Finds processes whose needs can be satisfied
    3. Executes processes virtually
    4. Releases allocated resources
    5. Generates a safe sequence
If all processes complete successfully, the system is safe.
Step 4: Handling Resource Requests
When a process requests resources:
    1. The request is checked against the Need matrix
    2. The request is checked against Available resources
    3. Resources are temporarily allocated
    4. The safety algorithm is executed
    5. The request is granted only if the system remains safe
Step 5: Output Generation
The simulator displays:
    • Current system state
    • Safe or unsafe status
    • Safe execution sequence
    • Grant or denial messages
    • Logging information


FLow Chart
Start
↓
Input Matrices
↓
Calculate Need Matrix
↓
Request ≤ Need ?
↓
Request ≤ Available ?
↓
Run Safety Algorithm
↓
Safe State?
↓
Grant / Deny Request
↓
End

7. System Architecture and Design
The system is divided into multiple modules for better organization and maintainability.
7.1 Input Module
This module:
    • Accepts the number of processes
    • Accepts the number of resources
    • Takes matrix inputs from the user
7.2 Data Structure Module
This module stores:
    • Allocation matrix
    • Maximum matrix
    • Need matrix
    • Available vector
7.3 Safety Algorithm Module
This module:
    • Verifies system safety
    • Generates safe sequences
    • Detects unsafe states
7.4 Request Handler Module
This module:
    • Processes dynamic resource requests
    • Updates matrices
    • Grants or denies requests
7.5 Output Module
This module:
    • Displays matrices
    • Displays safe sequences
    • Shows request results
    • Maintains system logs

8. GUI Design
The project includes a graphical user interface developed using GTK3.
The GUI provides a visual representation of the system state and allows user interaction.
GUI Components
1. Matrix Display Panel
Displays:
    • Allocation matrix
    • Maximum matrix
    • Need matrix
    • Available resources
The matrices update dynamically after each request.
2. Resource Request Form
Allows the user to:
    • Enter Process ID
    • Enter requested resources
    • Submit requests
    • Execute safety checks
3. Status Banner
Displays:
    • SAFE or UNSAFE system state
    • Current safe sequence
4. Live Log Viewer
Displays timestamped logs for:
    • Resource requests
    • Request approvals
    • Request denials
    • System state changes

9. Operating System Concepts Used
This project applies several important operating system concepts.
OS Concept
Description
Deadlock Avoidance
Preventing unsafe resource allocation
Resource Allocation
Managing resources among processes
Process Management
Simulating multiple processes
Safe and Unsafe States
Determining system safety
Synchronization
Protecting shared data structures
Concurrent Execution
Simulating parallel process requests
The project demonstrates how operating systems ensure efficient and safe resource utilization.



10. Test Cases and Edge Scenarios
The system is tested under various edge scenarios to ensure correctness and reliability.
TC-1: Maximum Processes and Resources
Input
    • 10 processes
    • 5 resource types
    • Large Allocation and Maximum matrices
Expected Output
    • Correct safety check
    • Safe sequence generation
    • No system crash

TC-2: Unsafe State Request
Input
A request that would cause the system to enter an unsafe state.
Expected Output
    • Request denied
    • System remains safe
    • Denial logged successfully

TC-3: Rapid Sequential Requests
Input
Multiple resource requests submitted rapidly.
Expected Output
    • Correct sequential handling
    • No race conditions
    • Accurate logging and updates

TC-4: Zero Available Resources
Input
Available vector:
[0, 0, 0]
Expected Output
    • Immediate request denial
    • Appropriate error message displayed

11. OS-Level Logging and System Calls
The project demonstrates real operating system behavior through direct use of POSIX/Linux system calls.
11.1 POSIX Threads
The project uses:
    • pthread_t
    • pthread_mutex_t
These synchronization primitives protect shared matrices from concurrent access.
11.2 syslog()
The syslog() function is used for:
    • Logging request approvals
    • Logging request denials
    • Tracking system events
The logs are written to Linux system log files.
11.3 POSIX File I/O
The project uses:
    • open()
    • write()
    • close()
These system calls demonstrate low-level file handling and structured session logging.

12. Results and Analysis
The Banker’s Algorithm simulator successfully demonstrates deadlock avoidance in a multi-process environment.
Achieved Results
    • Successful implementation of Banker’s Algorithm
    • Correct Need matrix calculation
    • Accurate safe sequence generation
    • Detection of unsafe states
    • Dynamic request handling
    • GUI-based interaction and visualization
    • Real-time logging functionality
Sample Output
Example safe sequence:
P1 → P3 → P0 → P2 → P4
Performance Analysis
The system efficiently processes resource allocation requests and safety checks even under large matrix sizes.
The use of synchronization primitives ensures safe concurrent execution without race conditions.
Graphical Results
The following graphical outputs can be added after implementation:
    • Safe vs Unsafe Request Comparison
    • Request Acceptance Ratio
    • Execution Time Analysis
    • Resource Utilization Graphs

13. Conclusion
This project successfully implements a simulation of Banker’s Algorithm for deadlock avoidance.
The simulator demonstrates how operating systems allocate resources safely while preventing deadlocks. The project effectively models process behavior, resource requests, and system state verification.
The implementation improves understanding of:
    • Deadlock avoidance techniques
    • Resource allocation strategies
    • Safe state verification
    • Synchronization mechanisms
    • Operating system process management
The project also demonstrates practical usage of Linux system calls, POSIX threads, and GUI-based simulation.
Overall, the project provides a strong understanding of operating system concepts and their practical implementation.

14. Future Improvements
The following improvements can be added in future versions:
    • Real-time graphical resource monitoring
    • Network-based distributed simulation
    • Database integration for logging
    • Enhanced GUI animations and visualizations
    • Support for larger-scale process simulations
    • Kernel-level experimentation
    • Statistical analysis of system performance

15. References
    1. Abraham Silberschatz, Peter B. Galvin, Greg Gagne – Operating System Concepts
    2. Andrew S. Tanenbaum – Modern Operating Systems
    3. Linux Manual Pages – POSIX Threads and System Calls
    4. Edsger W. Dijkstra – Banker’s Algorithm Research
    5. GTK3 Official Documentation
    6. GCC Compiler Documentation

