/*
Quick script to test hardware capabilities in C
- Starting with a CPU capability test with the
task of how many times per second the CPU can
update a defined running total 
*/

#include <stdio.h>
#include <time.h>

// Custom import
#include "metrics.h"

void running_total(void){
    int count = 1; 

    // Make long long to avoid number overflow
    long long total = 0; 
    long long upper_bound = 1e7;

    // Start the timer 
    clock_t start = clock();

    while (count <= upper_bound){
        total += count;

        // C syntax for incrementing by 1 
        // can also do int count += 1; 
        count++;
    }
    
    // Call clock() again with an end variable 
    // for the time after the loop has finished
    clock_t end = clock();

    // Calculate the time it took
    double elapsed_s = (double)(end-start) / CLOCKS_PER_SEC;

    // call RAM
    double ram_mib = peak_ram_mib();

    if (ram_mib >= 0.0) {
        printf("Peak RAM: %.2f MiB\n", ram_mib);
    }

    double cpu_seconds = process_cpu_seconds();

    if (cpu_seconds >= 0){
        printf("CPU Seconds: %.4f seconds\n", cpu_seconds);
    }

    // Print the final total 
    printf("The final total is %lld\n", total);
    printf("Elapsed time %f.", elapsed_s);
}

int main(){
    running_total();
    return 0;
}