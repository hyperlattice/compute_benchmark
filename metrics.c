// Mainly for memory right now 

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#endif

// custom 
#include "metrics.h"

#ifdef _WIN32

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

#else

// Retrieve RAM usage
double peak_ram_mib(void){
    struct rusage usage;

    if (getrusage(RUSAGE_SELF, &usage) != 0){
        return -1.0;
    }

#ifdef __APPLE__
    // macOS reports ru_maxrss in bytes
    return (double)usage.ru_maxrss / (1024.0 * 1024.0);
#else
    // Linux reports ru_maxrss in KiB
    return (double)usage.ru_maxrss / 1024.0;
#endif
}

// Retrieve CPU seconds
double process_cpu_seconds(void){
    struct rusage usage;

    if (getrusage(RUSAGE_SELF, &usage) != 0){
        return -1.0;
    }

    double user_s = (double)usage.ru_utime.tv_sec + (double)usage.ru_utime.tv_usec / 1e6;
    double sys_s = (double)usage.ru_stime.tv_sec + (double)usage.ru_stime.tv_usec / 1e6;

    return user_s + sys_s;
}

#endif