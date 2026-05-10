FAST – National University of Computer and Emerging Sciences
Department of Computer Science

Operating Systems (CS-2006)
Project Proposal
________________________________________
Simulation of Banker’s Algorithm for Deadlock Avoidance________________________________________
Submitted By
Name	Roll Number
Pareena Kumari	24K-0922
Maida Syed	24K-0918
Batool Mustafa	24K-0714
________________________________________
Submitted To
Course Instructor:
(Dr. Ghufran Ahmed)
________________________________________
Semester
Spring 2026
________________________________________
Submission Date
3/16/2026









1. Introduction / Background
Deadlock is a critical issue in operating systems where a set of processes become permanently blocked due to resource unavailability. To prevent such situations, deadlock avoidance techniques are used.
One of the most well-known algorithms for deadlock avoidance is the Banker’s Algorithm, which ensures that the system always remains in a safe state before allocating resources.
This project focuses on simulating Banker’s Algorithm by modeling processes, resource allocation, and system safety checks. The system will dynamically handle resource requests and determine whether granting a request keeps the system safe.
________________________________________
2. Problem Statement
In multi-process systems, improper allocation of resources can lead to deadlocks, causing system inefficiency or complete halt.
The problem is to design a system that can:
•	Simulate multiple processes and resource types
•	Handle dynamic resource requests
•	Ensure that resource allocation never leads to an unsafe state
The challenge lies in correctly implementing the safety algorithm, maintaining matrices, and verifying system states efficiently.
________________________________________
3. Objectives of the Project
The main objectives are:
•	To implement the Banker’s Algorithm for deadlock avoidance
•	To represent and manage:
o	Allocation matrix
o	Maximum matrix
o	Need matrix
•	To implement the safety algorithm
•	To process and validate dynamic resource requests
•	To identify safe and unsafe states
•	To simulate real-time system behavior
________________________________________

4. Scope of the Project
The project will include:
•	Simulation of multiple processes and resource types
•	Implementation of core Banker’s Algorithm logic
•	Dynamic handling of resource requests
•	Output of safe sequences
•	Detection of unsafe states
Additional features (selected):
•	Interactive user input
•	Randomized resource request generation
•	Logging system states (safe/unsafe)
•	Graphical User Interface (GTK3) 
•	Performance analysis
The project will not include real kernel-level integration but will simulate behavior at user level.
________________________________________
5. Literature Review / Related Work
The Banker’s Algorithm was introduced by Edsger W. Dijkstra as a resource allocation and deadlock avoidance algorithm.
It works by simulating resource allocation for processes and checking whether the system remains in a safe state. A safe state ensures that all processes can complete without causing a deadlock.
Various operating systems use similar strategies to manage resources safely. Academic implementations of Banker’s Algorithm are widely used in OS courses to demonstrate deadlock avoidance techniques.
________________________________________
6. Proposed System / Methodology
The system will simulate a resource allocation environment using the following steps:
1.	Initialize:
o	Number of processes
o	Number of resource types
o	Allocation, Maximum, and Available matrices
2.	Compute the Need matrix:
Need = Maximum – Allocation
3.	Apply the Safety Algorithm:
o	Check if a safe sequence exists
o	If yes, system is safe
4.	Handle resource requests:
o	Check if request ≤ Need
o	Check if request ≤ Available
o	Temporarily allocate resources
o	Run safety algorithm
o	Accept or reject request
5.	Display:
o	Safe sequence
o	System state (safe/unsafe)
________________________________________
7. System Architecture / Design
The system will consist of the following modules:
1. Input Module
•	Takes number of processes and resources
•	Accepts matrices
2. Data Structure Module
•	Stores Allocation, Maximum, Need, Available
3. Safety Algorithm Module
•	Checks system safety
•	Generates safe sequence
4. Request Handler Module
•	Processes new resource requests
•	Validates and updates system
5. Output Module
•	Displays results and logs states
________________________________________
8. Operating System Concepts Used
This project applies key OS concepts:
•	Deadlock avoidance
•	Resource allocation
•	Process management
•	Safe and unsafe states
•	System state verification
•	Synchronization concepts
________________________________________
9. Tools and Technologies
Tool	Purpose
C / C++	Core implementation
Linux Environment	Execution
GCC Compiler	Compilation
File Handling	Logging states
GTK3 (C++ GUI Library)	Graphical User Interface
POSIX Threads (pthreads)	Concurrent process simulation
syslog / POSIX file I/O	OS-level system call logging

________________________________________
10. Implementation Plan & Timeline
Week	Task
Week 1	Research and design
Week 2	Implement matrices and data structures
Week 3	Implement safety algorithm
Week 4	Implement request handling logic
Week 5	Add interactive input
Week 6	Add logging and random request generation
Week 7	Testing and debugging
Week 8	Documentation and final submission
________________________________________
11. GUI Design (GTK3)
The project will include a graphical user interface built using GTK3, the native Linux GUI toolkit. The GUI will run on Ubuntu and provide real-time visual feedback of the simulation state. The following components will be implemented:
1.	Matrix Display Panel: Uses GtkTreeView to display the Allocation, Maximum, Need, and Available matrices side by side, updating dynamically after each request.
2.	Resource Request Form: GtkEntry fields to input process ID and resource request vector, with “Submit Request” and “Run Safety Check” buttons.
3.	Status Banner: A GtkLabel indicator showing the current system state (SAFE / UNSAFE) and the computed safe sequence (e.g., P1 → P3 → P0 → P2 → P4).
4.	Live Log Viewer: A scrollable GtkTextView pane displaying timestamped log entries for every request grant or denial, mirroring the OS-level syslog output.
________________________________________
12. Test Cases for Edge Scenarios
The following structured test cases will be implemented to validate system behavior under edge conditions. Each test case will be provided as a pre-defined input file and verified against the expected output.
TC-1: Maximum Processes and Resources (Stress Test)
1.	Input: 10 processes, 5 resource types, Allocation and Maximum matrices filled near capacity.
2.	Expected Output: Correct safety check completion without crash; valid safe sequence or unsafe state reported.
TC-2: Unsafe State / Would-Be Deadlock Request
1.	Input: A resource request that, if granted, would leave the system with no safe sequence (circular wait scenario).
2.	Expected Output: Request is DENIED; system remains in previous safe state; denial is logged via syslog.
TC-3: Rapid Sequential Requests
1.	Input: Five resource requests submitted back-to-back in quick succession from different processes.
2.	Expected Output: Each request is evaluated sequentially with mutex-protected state; no race condition; all results correctly granted or denied; GUI and log updated after each.
TC-4: Zero Available Resources
1.	Input: Available vector is [0, 0, 0] – all resources are fully allocated. Any new resource request is submitted.
2.	Expected Output: Request is immediately DENIED at the Available check stage; no safety algorithm run needed; correct error message displayed in GUI.
________________________________________

13. OS-Level Logging and System Call Demonstrations
To demonstrate real OS-level behavior, the project will use the following POSIX/Linux system calls and interfaces directly in the C++ implementation:
1.	pthread_mutex_t / pthread_t: POSIX threads and mutexes to protect shared state matrices against concurrent access, demonstrating OS synchronization primitives.
2.	syslog(): POSIX system logging function to write grant/denial events to /var/log/syslog, demonstrating direct OS-level log interaction.
3.	open() / write() / close(): POSIX file I/O system calls used for structured session logging to a local log file, demonstrating low-level OS file operations.
________________________________________
14. Expected Results and Conclusion
The final product will be a Banker’s Algorithm simulator that:
•	Displays safe sequences
•	Identifies safe and unsafe states
•	Handles dynamic resource requests
•	Demonstrates deadlock avoidance
This project will enhance understanding of how operating systems manage resources efficiently and prevent deadlocks using algorithmic approaches.
        

