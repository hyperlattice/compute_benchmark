#include <stdio.h>
#include <time.h>

/*
Quick script to test hardware capabilities in C
- Starting with a CPU capability test with the
task of how many times per second the CPU can
update a defined running total 
*/
void running_total(void){
    int count = 1; 

    // Make long long to avoid number overflow
    long long total = 0; 

    int upper_bound = 1e6;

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

    // Print the final total 
    printf("The final total is %lld\n", total);

    // Elapsed 
    printf("Elapsed time %f.", elapsed_s);
}

int main(){
    running_total();
    return 0;
}