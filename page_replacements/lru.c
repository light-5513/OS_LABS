// LRU (Least Recently Used) Page Replacement Algorithm
#include <stdio.h>

int main() {
    // Variable declarations:
    // i, j, k = loop counters
    // n = length of reference string
    // f = number of frames
    // pf = page fault count
    // count = counter for display
    // rs[25] = reference string array
    // m[10] = frames array (-1 means empty)
    // time[10] = last used time for each frame
    // c = global time counter
    // min, index = for finding LRU page
    int i, j, k, n, f, pf = 0, count = 0, rs[25], m[10], time[10], c = 0;
    int min, index;

    // Input: Get reference string length
    printf("\n Enter the length of reference string -- ");
    scanf("%d", &n);
    
    // Input: Get the reference string (pages to be accessed)
    printf("\n Enter the reference string -- ");
    for (i = 0; i < n; i++)
        scanf("%d", &rs[i]);
    
    // Input: Get number of frames available
    printf("\n Enter no. of frames -- ");
    scanf("%d", &f);

    // Initialize all frames as empty (-1) and time as 0
    for (i = 0; i < f; i++) {
        m[i] = -1;
        time[i] = 0; // Initialize time
    }

    // Start the page replacement process
    printf("\n The Page Replacement Process is -- \n");
    
    // Process each page in the reference string
    for (i = 0; i < n; i++) {
        c++; // Global time counter increments for each page access
        
        // Check for Page Hit (page already in memory)
        int hit = 0;
        for (k = 0; k < f; k++) {
            if (m[k] == rs[i]) {
                time[k] = c; // Update time used
                hit = 1;
                break;
            }
        }

        // If Page Miss (page not in memory)
        if (hit == 0) {
            // Find LRU (Least Recently Used) page by finding minimum time
            min = time[0];
            index = 0;
            for (j = 1; j < f; j++) {
                if (time[j] < min) {
                    min = time[j];
                    index = j;
                }
            }
            
            // Replace the LRU page with the new page
            m[index] = rs[i];
            time[index] = c; // Update time with current access time
            pf++; // Increment page fault counter

            // Print current state of frames
            for (count = 0; count < f; count++)
                printf("\t%d", m[count]);
            printf("\tPF No. %d", pf); // Print page fault number
        }
        printf("\n");
    }
    
    // Output: Print total number of page faults
    printf("\n The number of Page Faults using LRU are %d", pf);
    return 0;
}