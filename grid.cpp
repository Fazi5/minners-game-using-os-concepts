#include "grid.h"
#include <cstdlib>
#include <ctime>

Grid::Grid(int s) : size(s) {
    cells.resize(size, std::vector<CellType>(size, EMPTY));
}

CellType Grid::getCell(int r, int c) const {
    if (!isValid(r, c)) return EMPTY; // Should not happen with valid logic
    return cells[r][c];
}

void Grid::setCell(int r, int c, CellType type) {
    if (isValid(r, c)) {
        cells[r][c] = type;
    }
}

bool Grid::isValid(int r, int c) const {
    return r >= 0 && r < size && c >= 0 && c < size;
}

bool Grid::isEmpty(int r, int c) const {
    return isValid(r, c) && cells[r][c] == EMPTY;
}

void Grid::addDepot(int r, int c) {
    setCell(r, c, DEPOT);
}

void Grid::addStation(int r, int c) {
    setCell(r, c, RECHARGE);
}

void Grid::placeResourceRandomly(CellType type) {
    // Simple random placement attempt
    // In a real game, might want a more robust "find empty" logic
    // but random retry is fine for loose density.
    int attempts = 0;
    while (attempts < 50) {
        int r = rand() % size;
        int c = rand() % size;
        
        std::lock_guard<std::mutex> lock(gridMutex);
        if (cells[r][c] == EMPTY) {
            cells[r][c] = type;
            return;
        }
        attempts++;
    }
}

void Grid::placeHazardRandomly() {
    int attempts = 0;
    while (attempts < 50) {
        int r = rand() % size;
        int c = rand() % size;
        
        std::lock_guard<std::mutex> lock(gridMutex);
        // Don't overwrite vital things (Depot, Stations)
        // Overwriting resources is arguably annoying but allowed.
        // Let's stick to Empty to be safe.
        if (cells[r][c] == EMPTY) {
            cells[r][c] = HAZARD;
            return;
        }
        attempts++;
    }
}

void Grid::removeHazardRandomly() {
     // Scan for hazards and remove one randomly
     std::vector<Position> hazards;
     {
         std::lock_guard<std::mutex> lock(gridMutex);
         for(int i=0; i<size; ++i) {
             for(int j=0; j<size; ++j) {
                 if(cells[i][j] == HAZARD) {
                     hazards.push_back({i, j});
                 }
             }
         }
         
         if(!hazards.empty()) {
             int idx = rand() % hazards.size();
             cells[hazards[idx].r][hazards[idx].c] = EMPTY;
         }
     }
}
