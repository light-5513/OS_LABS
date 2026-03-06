#include <stdio.h>

int main() {
    int i, j, k, f, pf = 0, count = 0, rs[25], m[10], n;

    printf("\n Enter the length of reference string -- ");
    scanf("%d", &n);
    printf("\n Enter the reference string -- ");
    for (i = 0; i < n; i++)
        scanf("%d", &rs[i]);
    printf("\n Enter no. of frames -- ");
    scanf("%d", &f);

    for (i = 0; i < f; i++)
        m[i] = -1; // Initialize frames as empty

    printf("\n The Page Replacement Process is -- \n");
    
    // j tracks the position to insert/replace (FIFO logic)
    j = 0; 
    
    for (i = 0; i < n; i++) {
        // Check if page is already in memory
        for (k = 0; k < f; k++) {
            if (m[k] == rs[i])
                break;
        }

        // If page is not found (Miss)
        if (k == f) {
            m[j] = rs[i]; // Replace at current FIFO index
            j = (j + 1) % f; // Move to next frame (circular)
            pf++; // Increment page faults
            
            // Print current state
            for (count = 0; count < f; count++)
                printf("\t%d", m[count]);
            printf("\tPF No. %d", pf);
        }
        printf("\n");
    }
    printf("\n The number of Page Faults using FIFO are %d", pf);
    return 0;
}