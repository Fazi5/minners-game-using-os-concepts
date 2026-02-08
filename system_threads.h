#ifndef SYSTEM_THREADS_H
#define SYSTEM_THREADS_H

#include "grid.h"

// The function for the Resource Regeneration Thread
void resource_regen_thread(Grid* grid);

// The function for the Hazard Management Thread
void hazard_manager_thread(Grid* grid);

#endif // SYSTEM_THREADS_H
