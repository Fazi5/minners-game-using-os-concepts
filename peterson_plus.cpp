#include "peterson_plus.h"
#include <algorithm>
#include <thread>

PetersonPlus::PetersonPlus(int n) : numThreads(n) {
    level = new std::atomic<int>[n];
    // victim array size is n - 1 levels (0 to n-2)
    victim = new std::atomic<int>[n]; // Allocating n just to be safe, though we use indices 0..n-2

    for (int i = 0; i < n; ++i) {
        level[i].store(-1, std::memory_order_relaxed); // -1 means "level 0 but not interested" effectively? No, standard algorithm says level[i] >= L. Let's use 0..N-1 conceptual levels.
        // Standard Filter Algorithm:
        // level[i] initialized to 0. Integers 1..N-1 are the "waiting rooms/levels".
        // Entering CS is passing level N-1.
        // Let's stick to standard literature index:
        // level[i] = 0 means not interested.
        // ranges 1 to N-1.
    }
    // Initialize levels to 0
    for(int i=0; i<n; ++i) level[i].store(0);
}

PetersonPlus::~PetersonPlus() {
    delete[] level;
    delete[] victim;
}

void PetersonPlus::lock(int me) {
    for (int L = 1; L < numThreads; ++L) {
        // Announce valid interest in level L
        level[me].store(L, std::memory_order_seq_cst);
        
        // I am the victim for this level
        victim[L].store(me, std::memory_order_seq_cst);

        // Wait loop
        bool someoneElseHigher;
        do {
            someoneElseHigher = false;
            for (int k = 0; k < numThreads; ++k) {
                if (k != me) {
                    // Check if thread k is at same or higher level
                    if (level[k].load(std::memory_order_seq_cst) >= L) {
                        someoneElseHigher = true;
                        break;
                    }
                }
            }
            
            // If I'm no longer the victim, I can proceed
            // BUT condition is: Wait while (exists k: level[k] >= L) AND (victim[L] == me)
            if (someoneElseHigher && victim[L].load(std::memory_order_seq_cst) == me) {
                 // Yield to allow other threads to progress (Busy wait optimization)
                 std::this_thread::yield();
            } else {
                break; // Exit wait loop for this level
            }
        } while (true);
    }
}

void PetersonPlus::unlock(int me) {
    // Reset level to 0 (not interested)
    level[me].store(0, std::memory_order_seq_cst);
}
