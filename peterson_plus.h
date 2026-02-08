#ifndef PETERSON_PLUS_H
#define PETERSON_PLUS_H

#include <atomic>
#include <vector>

/**
 * PetersonPlus implements the Filter Lock algorithm (generalized Peterson's)
 * for N threads mutual exclusion.
 * 
 * Logic:
 * Levels: 0 to N-2
 * Thread i moves level by level.
 * At each level L:
 *   level[i] = L
 *   victim[L] = i
 *   Wait while (exists k != i such that level[k] >= L) AND (victim[L] == i)
 */
class PetersonPlus {
public:
    PetersonPlus(int numThreads);
    ~PetersonPlus();

    // Enter critical section
    void lock(int threadId);

    // Exit critical section
    void unlock(int threadId);

private:
    int numThreads;
    
    // We use std::atomic for thread safety without mutexes
    // level[i] indicates the current level thread i is trying to enter.
    // -1 means not interested.
    std::atomic<int>* level;

    // victim[L] stores the thread id that was the last to enter level L
    std::atomic<int>* victim;
};

#endif // PETERSON_PLUS_H
