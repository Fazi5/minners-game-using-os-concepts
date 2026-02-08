#ifndef MINER_H
#define MINER_H

#include "global.h"
#include "grid.h"
#include "peterson_plus.h"
#include <thread>
#include <atomic>

class Miner {
public:
    Miner(int id, Grid* grid, PetersonPlus* lock, Position startPos);
    ~Miner();

    void start();
    void stop();
    void join();
    
    // Accessors for UI
    int getId() const { return id; }
    Position getPosition() const { return pos; }
    int getEnergy() const { return energy; }
    int getCargo() const { return cargo; }
    int getScore() const { return score; }
    bool isActive() const { return active; }

private:
    void loop();
    void move();
    void tryMine(Position target);
    void tryRecharge();
    void deposit();
    
    Position findTarget(); // Simple AI helper

    int id;
    Grid* grid;
    PetersonPlus* miningLock; // Global Peterson lock for mining contention
    Position pos;
    
    std::atomic<int> energy;
    std::atomic<int> cargo;
    std::atomic<int> score;
    std::atomic<bool> active; // True if alive
    
    std::thread worker;
    
    // Stats
    int maxCargo = MAX_CARGO;
};

#endif // MINER_H
