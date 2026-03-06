#include <stdio.h>

int main() {
    int page_size, total_pages, no_of_frames, i;
    int page_table[50]; // Map: Index is Page No, Value is Frame No
    int logical_addr, physical_addr;
    int page_no, offset, frame_no;

    printf("\n --- Paging Technique Simulation --- \n");

    // 1. System Configuration
    printf("Enter Page Size (e.g., 1024, 4096): ");
    scanf("%d", &page_size);

    printf("Enter Total Number of Pages: ");
    scanf("%d", &total_pages);
    
    // 2. Initialize Page Table
    // We simulate filling the memory by assigning frames to pages
    printf("\n-- Enter Page Table Data --\n");
    for(i = 0; i < total_pages; i++) {
        printf("Enter Frame Number for Page %d: ", i);
        scanf("%d", &page_table[i]);
    }

    // 3. Address Translation
    printf("\n-- Address Translation --\n");
    printf("Enter a Logical Address: ");
    scanf("%d", &logical_addr);

    // Calculate Page Number and Offset
    page_no = logical_addr / page_size;
    offset = logical_addr % page_size;

    // Check if the page exists in our table
    if (page_no >= total_pages) {
        printf("\nError: Logical Address is out of bounds (Page %d does not exist).\n", page_no);
    } else {
        frame_no = page_table[page_no];
        
        // Calculate Physical Address
        physical_addr = (frame_no * page_size) + offset;

        printf("\n--------------------------------");
        printf("\nLogical Address:  %d", logical_addr);
        printf("\nPage Number:      %d", page_no);
        printf("\nPage Offset:      %d", offset);
        printf("\nFrame Number:     %d", frame_no);
        printf("\n--------------------------------");
        printf("\nCalculated Physical Address: %d", physical_addr);
        printf("\n--------------------------------\n");
    }

    return 0;
}