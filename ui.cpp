#include "ui.h"
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
#include <algorithm>
#include <map>

// ANSI Reset
#define RESET   "\033[0m"
// Colors
#define RED     "\033[31m"      // Hazard
#define GREEN   "\033[32m"      // Gas
#define YELLOW  "\033[33m"      // Ore
#define BLUE    "\033[34m"      // Crystal
#define MAGENTA "\033[35m"      // Recharge
#define CYAN    "\033[36m"      // Miner
#define WHITE   "\033[37m"      // Depot, Empty

void clear_screen() {
    // Portable-ish way to clear screen
    // std::cout << "\033[2J\033[1;1H"; 
    // Or just newlines if terminals don't support it, but most validation environments do.
    #ifdef _WIN32
        system("cls"); // Windows specific, but effective for console
    #else
        std::cout << "\033[2J\033[1;1H";
    #endif
}

void ui_thread(Grid* grid, std::vector<Miner*>& miners) {
    while (g_running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        
        clear_screen();
        
        int size = grid->getSize();
        
        // Build a display buffer to overlay miners
        std::vector<std::vector<std::string>> display(size, std::vector<std::string>(size, "."));
        
        // 1. Grid content
        for(int i=0; i<size; ++i) {
            for(int j=0; j<size; ++j) {
                CellType type = grid->getCell(i, j);
                if (type == CRYSTAL) display[i][j] = "C";
                else if (type == ORE) display[i][j] = "O";
                else if (type == GAS) display[i][j] = "G";
                else if (type == HAZARD) display[i][j] = "X";
                else if (type == RECHARGE) display[i][j] = "S";
                else if (type == DEPOT) display[i][j] = "D";
                else display[i][j] = ".";
            }
        }
        
        // 2. Overlay Miners
        for (auto* m : miners) {
            if (m->isActive()) {
                Position p = m->getPosition();
                if (grid->isValid(p.r, p.c)) {
                    display[p.r][p.c] = std::to_string(m->getId());
                }
            }
        }
        
        // 3. Print
        std::cout << "=== Cosmic Miners Simulation ===" << std::endl;
        for(int i=0; i<size; ++i) {
            for(int j=0; j<size; ++j) {
                std::cout << std::setw(2) << display[i][j] << " ";
            }
            std::cout << std::endl;
        }
        
        // 4. Stats
        std::cout << "\n--- Miner Stats ---" << std::endl;
        std::cout << std::left << std::setw(5) << "ID" 
                  << std::setw(10) << "Energy" 
                  << std::setw(10) << "Cargo" 
                  << std::setw(10) << "Score" 
                  << "Status" << std::endl;
                  
        // Sort for leaderboard? 
        // We can just print and let user see. Reqs say "Leaderboard: Miners ranked by score (descending)".
        std::vector<Miner*> sortedMiners = miners;
        std::sort(sortedMiners.begin(), sortedMiners.end(), [](Miner* a, Miner* b){
            return a->getScore() > b->getScore();
        });

        int totalScore = 0;
        for (auto* m : sortedMiners) {
            std::cout << std::setw(5) << m->getId() 
                      << std::setw(10) << m->getEnergy() 
                      << std::setw(10) << m->getCargo() 
                      << std::setw(10) << m->getScore()
                      << (m->isActive() ? "Active" : "Dead") << std::endl;
            totalScore += m->getScore();
        }
        
        std::cout << "\nTotal Resources/Score: " << totalScore << std::endl;
        std::cout << "Controls: [P]ause, [Q]uit, [+]Faster, [-]Slower" << std::endl;
    }
}
