// Include standard I/O library for printf and scanf functions
#include <stdio.h>
// Include standard boolean library for true/false values
#include <stdbool.h>

// Main function - entry point of the program
int main() {
    // n = Total number of processes in the system (5 processes: P0, P1, P2, P3, P4)
    int n = 5; 
    // m = Total number of resource types available (3 resource types)
    int m = 3; 

    // Allocation Matrix: 2D array storing resources currently assigned to each process
    // Each row represents a process (P0 to P4)
    // Each column represents a resource type
    // Example: P0 has 0 of resource 0, 1 of resource 1, 0 of resource 2
    int alloc[5][3] = { { 0, 1, 0 }, // P0: allocated resources
                        { 2, 0, 0 }, // P1: allocated resources
                        { 3, 0, 2 }, // P2: allocated resources
                        { 2, 1, 1 }, // P3: allocated resources
                        { 0, 0, 2 } };// P4: allocated resources

    // MAX Matrix: 2D array storing maximum resource demand of each process
    // This represents the total resources each process might need at any time
    // Example: P0 may need max 7 of resource 0, 5 of resource 1, 3 of resource 2
    int max[5][3] = { { 7, 5, 3 }, // P0: maximum demand
                      { 3, 2, 2 }, // P1: maximum demand
                      { 9, 0, 2 }, // P2: maximum demand
                      { 2, 2, 2 }, // P3: maximum demand
                      { 4, 3, 3 } };// P4: maximum demand

    // Available Resources: Array storing how many resources are currently free in the system
    // Initially: 3 units of resource 0, 3 units of resource 1, 2 units of resource 2
    int avail[3] = { 3, 3, 2 }; 

    // f[]: Tracks which processes have finished execution (boolean array)
    // ans[]: Stores the safe sequence of processes if system is in safe state
    // ind: Index pointer for the ans[] array to store process numbers sequentially
    int f[5], ans[5], ind = 0;
    // Loop through all processes to initialize the finished array
    for (int k = 0; k < n; k++) {
        f[k] = 0; // Set all processes as unfinished (0 = not finished, 1 = finished)
    }

    // Step 1: Calculate the Need matrix
    // Need matrix represents additional resources required by each process
    // Formula: Need[i][j] = Max[i][j] - Allocation[i][j]
    int need[5][3]; // 2D array to store need of each process for each resource type
    // Loop through each process
    for (int i = 0; i < n; i++) {
        // Loop through each resource type
        for (int j = 0; j < m; j++) {
            // Calculate remaining resources needed: max demand - currently allocated
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    // Step 2: Find the Safe Sequence using Banker's Algorithm
    // This loop attempts to find a sequence where all processes can complete
    // Outer loop: tries up to n iterations to find all safe processes
    for (int k = 0; k < n; k++) {
        // Inner loop: check each process
        for (int i = 0; i < n; i++) {
            // Check if current process has not finished yet
            if (f[i] == 0) { // If process is not finished
                // Assume we can allocate resources to this process initially
                int can_allocate = 1; // Flag: 1 = can allocate, 0 = cannot allocate
                
                // Check if all resource needs can be satisfied by available resources
                // Loop through each resource type
                for (int j = 0; j < m; j++) {
                    // Compare needed resources with available resources
                    if (need[i][j] > avail[j]) {
                        // If this process needs more than available, we cannot satisfy it
                        can_allocate = 0; // Set flag to indicate we cannot allocate
                        break; // Exit loop early since we found a shortage
                    }
                }

                // If process can run to completion (all needs can be satisfied)
                if (can_allocate == 1) {
                    // Add this process number to the safe sequence
                    ans[ind++] = i; // Store process index and increment sequence counter
                    
                    // Release all resources allocated to this process back to the available pool
                    // When a process completes, it gives back all its allocated resources
                    for (int y = 0; y < m; y++) {
                        // Add back all resources this process was using
                        avail[y] += alloc[i][y]; // Increase available resources
                    }
                    // Mark this process as finished
                    f[i] = 1; // Set flag to indicate process has completed
                }
            }
        }
    }

    // Step 3: Check if all processes successfully finished and system is safe
    // isSafe flag determines if a safe sequence exists
    int isSafe = 1; // Initialize assuming system is safe (1 = safe, 0 = unsafe/deadlock)
    // Loop through all processes to verify all have finished
    for (int i = 0; i < n; i++) {
        // Check if any process could not be finished
        if (f[i] == 0) {
            // This means at least one process cannot complete
            isSafe = 0; // System is NOT in safe state
            // Print message indicating deadlock situation
            printf("The system is NOT in a safe state (Deadlock Avoided by rejecting).\n");
            break; // Exit loop after finding first unfinished process
        }
    }

    // Print the safe sequence if the system is safe (no deadlock detected)
    if (isSafe == 1) {
        // Display that system is in a safe state
        printf("The system is in a SAFE state.\n");
        // Print header for safe sequence
        printf("Safe Sequence: ");
        // Loop through all processes except the last one
        for (int i = 0; i < n - 1; i++) {
            // Print process number with arrow separator
            printf("P%d -> ", ans[i]); // ans[i] contains the process number
        }
        // Print the last process without arrow
        printf("P%d\n", ans[n - 1]);
    }

    // Return 0 to indicate successful program completion
    return 0;
}