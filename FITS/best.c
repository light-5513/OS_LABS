#include <stdio.h>

// Function to allocate memory to processes using Best Fit algorithm
// blockSize[]: array containing sizes of memory blocks
// m: number of memory blocks
// processSize[]: array containing sizes of processes
// n: number of processes
void bestFit(int blockSize[], int m, int processSize[], int n) {
    
    
    // Array to store the block number allocated to each process
    int allocation[n];

    //Initialize Allocation Array
    // Initially no block is allocated to any process
    for (int i = 0; i < n; i++) allocation[i] = -1;

    // Pick each process one by one and find the best fit block
    for (int i = 0; i < n; i++) {
        int bestIdx = -1; // Index of the best fit block
        
        
        // Traverse all blocks to find the best fit
        for (int j = 0; j < m; j++) {
            // If block can accommodate process
            if (blockSize[j] >= processSize[i]) {
                // If this block is better (smaller) than previously found best
                if (bestIdx == -1 || blockSize[bestIdx] > blockSize[j])
                    bestIdx = j;
            }
        }
        // If a suitable block was found
        if (bestIdx != -1) {
            allocation[i] = bestIdx; // Allocate block to process
            blockSize[bestIdx] -= processSize[i]; // Reduce available memory in this block
        }
    }

    // Print the allocation results
    printf("\nBest Fit Allocation:\nProcess No.\tProcess Size\tBlock no.\n");
    for (int i = 0; i < n; i++) {
        printf(" %d \t\t %d \t\t", i + 1, processSize[i]);
        if (allocation[i] != -1) // If allocated, print block number
            printf("%d\n", allocation[i] + 1); // +1 for 1-based indexing
        else // If not allocated
            printf("Not Allocated\n");
    }
}

int main() {
    // Example memory blocks
    int blockSize[] = {100, 500, 200, 300, 600};
    // Example process sizes
    int processSize[] = {212, 417, 112, 426};
    // Number of blocks
    int m = sizeof(blockSize) / sizeof(blockSize[0]);
    // Number of processes
    int n = sizeof(processSize) / sizeof(processSize[0]);

    // Call bestFit function to allocate memory
    bestFit(blockSize, m, processSize, n);
    return 0;
}