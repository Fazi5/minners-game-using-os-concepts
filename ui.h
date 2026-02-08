#ifndef UI_H
#define UI_H

#include "grid.h"
#include "miner.h"
#include <vector>

void ui_thread(Grid* grid, std::vector<Miner*>& miners);

#endif // UI_H
