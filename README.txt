# Cosmic Miners: Resource Extraction Simulation

## Overview
A multithreaded C++11 simulation of autonomous miners collecting resources on a dynamic grid. This project demonstrates core operating system concepts including concurrency, thread management, and custom synchronization using the Peterson-Plus (Filter Lock) algorithm.

## Compilation
You can compile the project using `g++` with C++11 support and pthread.

```bash
g++ -std=gnu++11 -pthread -o cosmic_miners main.cpp grid.cpp miner.cpp peterson_plus.cpp ui.cpp system_threads.cpp
```

## Running the Program
Run the executable from the terminal. You can optionally provide arguments:

```bash
./cosmic_miners [R_Value] [Roll_Number] [Num_Miners]
```

Example:
```bash
./cosmic_miners 50 21X-1234 4
```

- Default R: 50
- Default Roll: "21X-1234"
- Default Miners: 4 (Min 4, Max 10)

## Controls
- `P`: Pause / Resume
- `Q`: Quit
- `+`: Increase Speed (Reduce delays)
- `-`: Decrease Speed (Increase delays)

## Board Size Calculation Logic
The board size `N` is calculated based on the provided inputs (R and Roll Number):
1. Extract last two digits of roll number (`L2`).
2. `S = R + L2`
3. `M = S % 30`
4. Adjust `M`: 
   - If `M < 12`, `M += 10`.
   - If `M > 25`, `M -= 8`.
5. `N = M` (clamped between 12 and 25).

## Synchronization & Correctness Proofs

The core "Resource Mining" critical section is protected by a custom `PetersonPlus` class (Filter Algorithm) instead of `std::mutex`.

### 1. Mutual Exclusion
The Filter Algorithm (Peterson-Plus) ensures that for a thread to enter level `L`, it must satisfy:
- It is NOT the victim of level `L` (meaning someone else arrived after it and became the victim), OR
- No other thread is at level `L` or higher.
Since there are `N-1` levels, and at each level at least one thread is held back (the victim), only one thread can successfully pass level `N-1` and enter the critical section. Thus, mutual exclusion is guaranteed.

### 2. Progress
If no thread is in the critical section and some threads want to enter, at least one thread will be at the highest occupied level `L`. If it is the only one at that level, it proceeds. If there are multiple, one is NOT the victim (the victim variable can only hold one ID), so at least one thread can proceed. Deadlock is impossible because there is always a "winner" at each level.

### 3. Bounded Waiting
The "Level" mechanism inherently provides fairness. A thread `A` might be overtaken by `B` at a specific level, but `B` then becomes the "victim" of the next level or pushes `A` forward. More formally, the Filter Algorithm guarantees starvation freedom because a thread that is waiting is overtaken a bounded number of times (related to N) before it eventually becomes the priority thread that enters.

## Limitations
- Input handling is via standard `cin`, which blocks the input thread. To quit properly, press `Q` then `Enter`.
- The terminal output uses ANSI escape codes for clearing the screen, which works on most Linux/Mac terminals and modern Windows consoles, but might look messy in raw CMD if ANSI is not enabled.
