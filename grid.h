#ifndef GRID_H
#define GRID_H

#include "global.h"
#include <vector>
#include <mutex>

class Grid {
public:
    Grid(int size);

    // Basic access
    CellType getCell(int r, int c) const;
    void setCell(int r, int c, CellType type);
    int getSize() const { return size; }
    
    // Thread-safe modification for Environment threads (Regen, Hazards)
    // These typically don't compete with miners in the same critical instant 
    // in a way that requires Peterson. We can use std::mutex for map integrity.
    // However, if a Miner is mining, we shouldn't change the cell type from under them.
    // So we might need a general lock.
    void placeResourceRandomly(CellType type);
    void placeHazardRandomly();
    void removeHazardRandomly(); // Optional
    
    // For Initialization
    void addDepot(int r, int c);
    void addStation(int r, int c);
    
    // Helpers
    bool isValid(int r, int c) const;
    bool isEmpty(int r, int c) const;

    // Mutex for general state updates (Regen vs Display vs Hazard)
    std::mutex gridMutex; 

private:
    int size;
    std::vector<std::vector<CellType>> cells;
};

#endif // GRID_H
