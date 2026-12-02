// Mainly for memory right now 

#include <windows.h>
#include <psapi.h>

// custom 
#include "metrics.h"

// Retrieve RAM usage
double peak_ram_mib(void){
    PROCESS_MEMORY_COUNTERS memory;

    if (!GetProcessMemoryInfo(GetCurrentProcess(), &memory, sizeof(memory))){
    
        return -1.0;
    }
    
    return memory.PeakWorkingSetSize / (1024.0 * 1024.0);
}