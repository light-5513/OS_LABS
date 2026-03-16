#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main() {
    // 1. Generate the exact same key using the same file and ID (65)
    key_t key = ftok("shmfile", 65);
    if (key == -1) {
        printf("Error: 'shmfile' not found.\n");
        return 1;
    }

    // 2. Get the existing shared memory segment
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);

    // 3. Attach the memory segment to this process
    char *str = (char*) shmat(shmid, (void*)0, 0);

    // 4. Read the data from the shared memory
    printf("Data read from memory: %s", str);

    // 5. Detach the memory from this process
    shmdt(str);

    // 6. DESTROY the shared memory segment so it doesn't sit in RAM forever
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}