#include <stdio.h>

int main() {
    int i, j, k, n, f, pf = 0, count = 0, rs[25], m[10], freq[10];
    int min, index;

    printf("\n Enter the length of reference string -- ");
    scanf("%d", &n);
    printf("\n Enter the reference string -- ");
    for (i = 0; i < n; i++)
        scanf("%d", &rs[i]);
    printf("\n Enter no. of frames -- ");
    scanf("%d", &f);

    for (i = 0; i < f; i++) {
        m[i] = -1;
        freq[i] = 0; // Initialize frequency
    }

    printf("\n The Page Replacement Process is -- \n");
    for (i = 0; i < n; i++) {
        int hit = 0;
        
        // Check Hit
        for (k = 0; k < f; k++) {
            if (m[k] == rs[i]) {
                freq[k]++; // Increase frequency count
                hit = 1;
                break;
            }
        }

        // If Miss
        if (hit == 0) {
            // Find LFU (minimum frequency)
            // If there is a tie, this simple logic picks the first one (low index)
            min = freq[0];
            index = 0;
            
            // Check for empty slots first
            int emptySlot = -1;
            for(j=0; j<f; j++) {
                if(m[j] == -1) {
                    emptySlot = j;
                    break;
                }
            }

            if(emptySlot != -1) {
                index = emptySlot;
            } else {
                for (j = 1; j < f; j++) {
                    if (freq[j] < min) {
                        min = freq[j];
                        index = j;
                    }
                }
            }

            m[index] = rs[i];
            freq[index] = 1; // Reset freq for new page
            pf++;

            for (count = 0; count < f; count++)
                printf("\t%d", m[count]);
            printf("\tPF No. %d", pf);
        }
        printf("\n");
    }
    printf("\n The number of Page Faults using LFU are %d", pf);
    return 0;
}