#include <stdio.h>

// Function to allocate memory to processes using Worst Fit algorithm
// blockSize[]: Array containing sizes of memory blocks
// m: Number of memory blocks
// processSize[]: Array containing sizes of processes
// n: Number of processes
void worstFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n]; // Stores block index for each process, -1 if not allocated
    // Initialize all allocations as -1 (not allocated)
    for (int i = 0; i < n; i++) allocation[i] = -1;

    // Pick each process and find the worst fit block for it
    for (int i = 0; i < n; i++) {
        int wstIdx = -1; // Index of the worst fit block
        // Traverse all blocks to find the largest block that fits the process
        for (int j = 0; j < m; j++) {
            // If block can accommodate process
            if (blockSize[j] >= processSize[i]) {
                // If this is the first suitable block or it is larger than the current worst
                if (wstIdx == -1 || blockSize[wstIdx] < blockSize[j])
                    wstIdx = j;
            }
        }
        // If a suitable block was found
        if (wstIdx != -1) {
            allocation[i] = wstIdx; // Allocate block j to process i
            blockSize[wstIdx] -= processSize[i]; // Reduce available memory in this block
        }
    }

    // Print the allocation results
    printf("\nWorst Fit Allocation:\nProcess No.\tProcess Size\tBlock no.\n");
    for (int i = 0; i < n; i++) {
        printf(" %d \t\t %d \t\t", i + 1, processSize[i]);
        if (allocation[i] != -1) // If allocated, print block number (1-based)
            printf("%d\n", allocation[i] + 1);
        else // If not allocated
            printf("Not Allocated\n");
    }
}

int main() {
    // Example block sizes
    int blockSize[] = {100, 500, 200, 300, 600};
    // Example process sizes
    int processSize[] = {212, 417, 112, 426};
    int m = sizeof(blockSize) / sizeof(blockSize[0]); // Number of blocks
    int n = sizeof(processSize) / sizeof(processSize[0]); // Number of processes

    // Call worstFit function to perform allocation
    worstFit(blockSize, m, processSize, n);
    return 0;
}