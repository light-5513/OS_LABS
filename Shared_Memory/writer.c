#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main() {
    // 1. Generate unique key
    // ftok requires a real file. We check if it fails to prevent a crash.
    key_t key = ftok("shmfile", 65);
    if (key == -1) {
        printf("Error: You need to create an empty file named 'shmfile' first!\n");
        printf("Run this in your terminal: touch shmfile\n");
        return 1;
    }

    // 2. Create the shared memory segment (Size: 1024 bytes)
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);

    // 3. Attach the memory segment to this process
    char *str = (char*) shmat(shmid, (void*)0, 0);

    // 4. Write data to the shared memory
    printf("Write Data: ");
    fgets(str, 1024, stdin);
    printf("Data successfully written in memory: %s", str);

    // 5. Detach the memory from this process
    shmdt(str);

    return 0;
}