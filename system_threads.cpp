#include "system_threads.h"
#include <thread>
#include <chrono>

void resource_regen_thread(Grid* grid) {
    while (g_running) {
        if (g_paused) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(REGENERATION_INTERVAL));
        
        // Randomly place resources
        // Probabilities: Gas (High), Ore (Med), Crystal (Low)
        int r = rand() % 100;
        if (r < 60) {
            grid->placeResourceRandomly(GAS);
        } else if (r < 90) {
            grid->placeResourceRandomly(ORE);
        } else {
            grid->placeResourceRandomly(CRYSTAL);
        }
    }
}

void hazard_manager_thread(Grid* grid) {
    while (g_running) {
        if (g_paused) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(HAZARD_INTERVAL));
        
        // Add a hazard
        grid->placeHazardRandomly();
        
        // Remove old hazards?
        // Simple logic: maintain equilibrium or just random add/remove
        if (rand() % 2 == 0) {
            grid->removeHazardRandomly();
        }
    }
}
