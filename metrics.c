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

// Retrieve CPU seconds
double process_cpu_seconds(void){
    FILETIME creation_time, exit_time, kernel_time, user_time;

    if (!GetProcessTimes(GetCurrentProcess(),
        &creation_time, &exit_time, &kernel_time, &user_time)){
        return -1.0;
    }

    // calculations for cpu seconds 
    ULARGE_INTEGER kernel_ticks, user_ticks;

    // Calculate kernel ticks 
    // HighPart and LowPart are two halves that form the total ticks
    kernel_ticks.HighPart = kernel_time.dwHighDateTime;
    kernel_ticks.LowPart = kernel_time.dwLowDateTime;

    // Calculate user ticks 
    user_ticks.HighPart = user_time.dwHighDateTime;
    user_ticks.LowPart = user_time.dwLowDateTime;

    // Divide 
    return (kernel_ticks.QuadPart + user_ticks.QuadPart) / 100000000.0;
}