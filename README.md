# CPU Scheduling Simulator — CSE 4733 Operating Systems

A CPU scheduling simulator built in C++ implementing three classic scheduling algorithms: First Come First Served (FCFS), Shortest Job First (SJF), and Round Robin (RR). Computes and compares waiting time and turnaround time across all three algorithms for the same set of processes.

---

## Features

- **First Come First Served (FCFS)** — processes are executed in arrival order
- **Shortest Job First (SJF)** — process with the shortest burst time runs next
- **Round Robin (RR)** — each process gets a fixed time quantum (2ms) in circular order
- **Per-process metrics** — completion time, waiting time, and turnaround time
- **Average metrics** — average waiting and turnaround time for each algorithm
- **Polymorphic design** — all schedulers implement a shared `IProcess` interface
- **Smart pointer memory management** — uses `std::shared_ptr` throughout

---

## Scheduling Algorithms

### First Come First Served
Processes are executed in the order they arrive. Simple but can lead to the convoy effect where short processes wait behind long ones.

### Shortest Job First
Always picks the process with the smallest burst time next. Minimizes average waiting time but requires knowing burst times in advance.

### Round Robin
Each process gets a time quantum (2ms). If not finished, it's re-queued. Provides fair CPU time distribution and better response times for interactive systems.

---

## How to Build and Run

### Prerequisites
- GCC / G++
- CMake 3.10+

### Build
```bash
mkdir build
cd build
cmake ..
make
```

### Run
```bash
./Lab2
```

### Example Output
```
First Come First Served Scheduling:
Process ID  Completion Time  Burst Time  Arrival Time  Waiting Time  Turnaround Time
  ...
  Average Waiting Time: 12.4
  Average Turnaround Time: 18.6

Shortest Job First Scheduling:
  ...

Round Robin Scheduling:
  ...
```

---

## Project Structure

```
cpu-scheduling-simulator/
├── CMakeLists.txt
├── src/
│   ├── main.cpp                    # Runs all three scheduling algorithms
│   ├── process.cpp                 # Process implementation
│   ├── first_come_first_served.cpp # FCFS algorithm
│   ├── shortest_job_first.cpp      # SJF algorithm
│   └── round_robin.cpp             # Round Robin algorithm
└── include/
    └── cse4733/
        ├── IProcess.hpp                  # Abstract process interface
        ├── process.hpp                   # Process class
        ├── first_come_first_served.hpp   # FCFS header
        ├── shortest_job_first.hpp        # SJF header
        └── round_robin.hpp              # Round Robin header
```

---

## Key Concepts Demonstrated

- **CPU scheduling algorithms** — core OS process management concepts
- **Turnaround and waiting time** — standard scheduling performance metrics
- **Polymorphism** — abstract `IProcess` interface with multiple implementations
- **Smart pointers** — `std::shared_ptr` for safe memory management
- **STL containers** — `std::queue` and `std::vector` for process management

---

## Built With

- C++17
- CMake

---

## Author

**Cyrus** — Computer Science, Mississippi State University  
[GitHub](https://github.com/Cymerican)
