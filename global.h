#ifndef GLOBAL_H
#define GLOBAL_H

#include <string>
#include <vector>
#include <atomic>
#include <chrono>

// --- Configuration Constants ---
// Limits
const int MAX_MINERS = 10;
const int MIN_MINERS = 4;
const int MAX_BOARD_SIZE = 25;
const int MIN_BOARD_SIZE = 12;

// Resource Values & Timing
const int VAL_CRYSTAL = 15;
const int VAL_ORE = 8;
const int VAL_GAS = 3;

// Delays (ms) - Base times, can be scaled
const int MINING_TIME_CRYSTAL = 800;
const int MINING_TIME_ORE = 500;
const int MINING_TIME_GAS = 200;
const int MOVEMENT_DELAY = 300;
const int REGENERATION_INTERVAL = 3000;
const int HAZARD_INTERVAL = 5000;

// Energy Costs
const int COST_MOVE = 2;
const int COST_MINE = 5;
const int COST_IDLE = 0;
const int MAX_ENERGY = 100;
const int MAX_CARGO = 10;

// --- Types ---

enum CellType {
    EMPTY = 0,
    CRYSTAL = 'C',
    ORE = 'O',
    GAS = 'G',
    HAZARD = 'X',
    RECHARGE = 'S',
    DEPOT = 'D'
};

struct Position {
    int r, c;
    bool operator==(const Position& other) const {
        return r == other.r && c == other.c;
    }
};

// Simple struct to hold board config
struct GameConfig {
    int boardSize;
    int numMiners;
    int maxGameTimeSec;
    int scoreGoal;
};

// Global state flags
extern std::atomic<bool> g_running;
extern std::atomic<bool> g_paused;
extern std::atomic<int> g_speedFactor; // < 100 means faster (delay * factor / 100)

#endif // GLOBAL_H
