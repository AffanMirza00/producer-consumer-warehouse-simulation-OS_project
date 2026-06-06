# Producer-Consumer Warehouse Simulation

A multi-threaded C program simulating a warehouse environment using the classic Producer-Consumer problem. Built as part of an Operating Systems course to demonstrate process synchronization using POSIX threads, semaphores, and mutexes.

---

## Overview

This project implements a bounded-buffer Producer-Consumer simulation where multiple producer threads generate items and place them into a shared warehouse buffer, while multiple consumer threads retrieve and process those items. The simulation uses synchronization primitives to prevent race conditions and ensure thread-safe access to shared resources.

---

## Concepts Demonstrated

- **POSIX Threads (pthreads)** — concurrent execution of multiple producer and consumer threads
- **Semaphores** — controlling access based on buffer capacity (`empty`) and item availability (`full`)
- **Mutex Locks** — ensuring mutual exclusion when accessing the shared buffer
- **Circular Queue** — efficient buffer management using modulo-based index wrapping
- **Dynamic Memory Allocation** — runtime buffer sizing using `malloc`

---

## Features

- Configurable number of producers, consumers, and buffer (warehouse) capacity
- Circular buffer with dynamic size set at runtime
- Color-coded terminal output for easy differentiation between producers and consumers
- Real-time buffer state display after every produce/consume operation
- Automatic termination after a defined number of items (`MAX_ITEMS = 20`)
- Activity log saved to `warehouse_log.txt` with full produce/consume history and final statistics

---

## Project Structure

```
producer-consumer-warehouse-simulation-OS_project/
├── OSProject.c          # Main source file
├── .gitignore           # Ignores compiled output and log files
└── README.md            # Project documentation
```

---

## Requirements

- GCC compiler
- POSIX-compliant OS (Linux / WSL on Windows)

---

## Compilation & Execution

**Compile:**
```bash
gcc OSProject.c -o warehouse -lpthread
```

**Run:**
```bash
./warehouse
```

**You will be prompted to enter:**
```
Enter Number of Producers: 2
Enter Number of Consumers: 3
Enter Warehouse Capacity: 5
```

---

## How It Works

1. The program initializes a shared buffer of user-defined size, filled with `-1` (empty markers)
2. Two semaphores are initialized — `empty` (starts at buffer size) and `full` (starts at 0)
3. Producer threads repeatedly generate random items (0–99) and place them into the buffer, blocking when the buffer is full
4. Consumer threads repeatedly retrieve items from the buffer, blocking when the buffer is empty
5. A mutex ensures only one thread modifies the buffer at any given time
6. The simulation terminates after `MAX_ITEMS` (20) items have been both produced and consumed
7. All activity is logged to `warehouse_log.txt`

---

## Sample Output

```
Producer 1 produced item 47 at position 0
Warehouse Buffer: [ 47 _ _ _ _ ]

Consumer 2 consumed item 47 from position 0
Warehouse Buffer: [ _ _ _ _ _ ]
```

---

## Synchronization Design

| Primitive | Purpose |
|-----------|---------|
| `sem_t empty` | Tracks available empty slots — producers wait when 0 |
| `sem_t full` | Tracks filled slots — consumers wait when 0 |
| `pthread_mutex_t mutex` | Prevents simultaneous buffer access by multiple threads |

The correct acquisition order is: `sem_wait` → `mutex_lock` → critical section → `mutex_unlock` → `sem_post`. Reversing this order would cause a deadlock.

---

## Log File

After execution, `warehouse_log.txt` contains a full record of every produce and consume event, along with final statistics:

```
Producer 1 produced item 47 at position 0
Consumer 2 consumed item 47 from position 0
...
Total Produced Items: 20
Total Consumed Items: 20
```

---

## Course Information

| | |
|---|---|
| **Subject** | Operating Systems |
| **Topic** | Process Synchronization |
| **Language** | C |
| **Platform** | Linux / WSL (Ubuntu) |

---

## Author

**Affan Mirza**  
GitHub: [@AffanMirza00](https://github.com/AffanMirza00)
