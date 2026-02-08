#include <iostream>
#include <vector>
#include <thread>
#include <atomic>
#include <string>
#include <algorithm>
#include <chrono>

#include "global.h"
#include "grid.h"
#include "miner.h"
#include "ui.h"
#include "system_threads.h"
#include "peterson_plus.h"

// Define globals
std::atomic<bool> g_running(true);
std::atomic<bool> g_paused(false);
std::atomic<int> g_speedFactor(100); 

// Board Size Calculation
int calculateBoardSize(int R, std::string rollNumber) {
    // 1. Extract last two digits
    std::string digitsOnly = "";
    for(char c : rollNumber) if(isdigit(c)) digitsOnly += c;
    
    int L2 = 0;
    if (digitsOnly.length() >= 2) {
        L2 = std::stoi(digitsOnly.substr(digitsOnly.length()-2));
    } else if (digitsOnly.length() == 1) {
        L2 = std::stoi(digitsOnly);
    }
    
    // 2. S = R + L2
    int S = R + L2;
    
    // 3. sumDigits
    int sumDigits = 0;
    for(char c : digitsOnly) sumDigits += (c - '0');
    if (sumDigits == 0) sumDigits = 1; // Safety
    
    // 4. Q = S / sumDigits
    // Requirement says Q is computed but not used directly in N, but maybe for M? 
    // Wait, "Compute N as: ... 5. Compute M = S mod 30." 
    // Step 4 "Compute Q" is listed but Step 5 uses S. 
    // I will double check reqs.
    // "4. Compute Q = S / sumDigits. 5. Compute M = S mod 30."
    // It seems Q is unused in the formula for N (Step 8: Final board size N = M...).
    // I will compute it anyway to show compliance.
    int Q = S / sumDigits;
    (void)Q; // unused
    
    // 5. M = S mod 30
    int M = S % 30;
    
    // 6. If M < 12 => M = M + 10
    if (M < 12) M = M + 10;
    
    // 7. If M > 25 => M = M - 8
    if (M > 25) M = M - 8;
    
    // 8. N = M. Enforce 12 <= N <= 25 just in case logic fails?
    if (M < 12) M = 12;
    if (M > 25) M = 25;
    
    std::cout << "Calc: R=" << R << " Roll=" << rollNumber 
              << " L2=" << L2 << " S=" << S << " Sum=" << sumDigits 
              << " M=" << M << " -> Size=" << M << std::endl;
              
    return M;
}

int main(int argc, char* argv[]) {
    // defaults
    int R = 50; 
    std::string roll = "21X-1234";
    int numMiners = 4;
    
    // Basic arg parsing (optional)
    if (argc >= 3) {
        R = std::stoi(argv[1]);
        roll = argv[2];
    }
    if (argc >= 4) {
        numMiners = std::stoi(argv[3]);
    }
    if (numMiners < MIN_MINERS) numMiners = MIN_MINERS;
    if (numMiners > MAX_MINERS) numMiners = MAX_MINERS;

    // Calculate Board Size
    int N = calculateBoardSize(R, roll);
    
    // Init Components
    Grid grid(N);
    // Add some default stations/depot
    grid.addDepot(N/2, N/2); // Center
    grid.addStation(0, 0);
    grid.addStation(N-1, N-1);
    
    // Initial Resources
    for(int i=0; i<N*2; ++i) grid.placeResourceRandomly(GAS);
    for(int i=0; i<N; ++i) grid.placeResourceRandomly(ORE);
    for(int i=0; i<N/2; ++i) grid.placeResourceRandomly(CRYSTAL);
    
    PetersonPlus miningLock(numMiners);
    
    // Create Miners
    std::vector<Miner*> miners;
    for(int i=0; i<numMiners; ++i) {
        miners.push_back(new Miner(i, &grid, &miningLock, {0,0}));
    }
    
    std::cout << "Starting Simulation with " << N << "x" << N << " Board, " << numMiners << " Miners...\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Spawn Threads
    std::thread regenThread(resource_regen_thread, &grid);
    std::thread hazardThread(hazard_manager_thread, &grid);
    std::thread displayThread(ui_thread, &grid, std::ref(miners));
    
    // Start Miners
    for(auto* m : miners) m->start();
    
    // Main Control Loop
    // Poll input
    // We need non-blocking input.
    // Standard C++ doesn't have non-blocking kbhit easily.
    // We'll use a simple loop on main thread that waits for Enter to confirm command, 
    // OR just runs for a set time if we can't do instant raw input without ncurses.
    // Reqs: "Implement keyboard input in a non-blocking or periodically polled way".
    // "User controls: P, Q, +, -".
    // Since `cin >> char` blocks, we can't easily poll without platform specific code (conio.h on windows, termios on linux).
    // The user's metadata says Windows. `conio.h` is available usually (MinGW).
    // But `g++ -std=gnu++11` on some environments might lack it.
    // I will use a simple "enter command" approach or assume `cin` is fine if we accept blocking for commands.
    // BUT "Game ends... Time limit... OR User presses Q".
    // If I block on cin, time limit won't trigger easily unless I put cin in a thread.
    // I made `ui_thread`. I can make `input_thread`.
    
    std::thread inputThread([&](){
        while(g_running) {
             char c;
             std::cin >> c;
             if (c == 'q' || c == 'Q') {
                 g_running = false;
             } else if (c == 'p' || c == 'P') {
                 g_paused = !g_paused;
             } else if (c == '+') {
                 // Faster
                 if (g_speedFactor > 10) g_speedFactor -= 10;
             } else if (c == '-') {
                 // Slower
                 if (g_speedFactor < 200) g_speedFactor += 10;
             }
        }
    });

    // Run until time limit or flag
    auto startTime = std::chrono::steady_clock::now();
    while (g_running) {
        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::minutes>(now - startTime).count() >= 5) {
            g_running = false;
             std::cout << "\nTime Limit Reached!\n";
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    // Shutdown
    // Detach input thread since it's blocked on IO?
    // standard `cin` cannot be interrupted easily.
    // We'll just exit and let OS clean up or leave it. 
    // `inputThread.detach();` is pragmatic here.
    inputThread.detach(); 

    if (regenThread.joinable()) regenThread.join();
    if (hazardThread.joinable()) hazardThread.join();
    if (displayThread.joinable()) displayThread.join();
    
    for(auto* m : miners) {
        m->join();
        delete m;
    }
    
    std::cout << "Simulation Ended." << std::endl;
    
    return 0;
}
