#include <stdio.h>

// Function to allocate memory to processes using First Fit algorithm
// blockSize[]: Array containing sizes of memory blocks
// m: Number of memory blocks
// processSize[]: Array containing sizes of processes
// n: Number of processes
void firstFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n]; // Array to store block number allocated to each process
    // Initialize all allocations as -1 (means not allocated)
    for (int i = 0; i < n; i++) allocation[i] = -1;

    // Pick each process one by one
    for (int i = 0; i < n; i++) {
        // Find the first block that is big enough for the current process
        for (int j = 0; j < m; j++) {
            if (blockSize[j] >= processSize[i]) {
                allocation[i] = j; // Assign block j to process i
                blockSize[j] -= processSize[i]; // Reduce available memory in block
                break; // Move to the next process
            }
        }
    }

    // Print the allocation result
    printf("\nFirst Fit Allocation:\nProcess No.\tProcess Size\tBlock no.\n");
    for (int i = 0; i < n; i++) {
        printf(" %d \t\t %d \t\t", i + 1, processSize[i]);
        if (allocation[i] != -1) // If allocated, print block number (1-based index)
            printf("%d\n", allocation[i] + 1);
        else // If not allocated, print message
            printf("Not Allocated\n");
    }
}

int main() {
    // Define block sizes (memory blocks available)
    int blockSize[] = {100, 500, 200, 300, 600};
    // Define process sizes (memory required by processes)
    int processSize[] = {212, 417, 112, 426};
    // Calculate number of blocks
    int m = sizeof(blockSize) / sizeof(blockSize[0]);
    // Calculate number of processes
    int n = sizeof(processSize) / sizeof(processSize[0]);

    // Call firstFit function to allocate memory
    firstFit(blockSize, m, processSize, n);
    return 0;
}