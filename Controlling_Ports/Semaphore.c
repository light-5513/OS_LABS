//a technique that manages concurent execution of processes using a simple integer value

#include <stdio.h>      // Standard I/O for printf
#include <pthread.h>    // POSIX threads library for multi-threading
#include <semaphore.h>  // Semaphore library for synchronization
#include <unistd.h>     // Sleep library to simulate work timing

#define MAX_PORTS 3     // Defining the system limit: only 3 ports can be open at once

sem_t port_limit;       // Declaring a semaphore object to track available "tokens" (ports)

void* access_port(void* arg) {
    int id = *(int*)arg; // Extracting the unique thread number from the void pointer

    printf("Thread %d: Requesting a port...\n", id);

    /* sem_wait: The OS checks the semaphore value.
       If value > 0: It decrements the value (takes a port) and continues.
       If value == 0: The OS puts this thread to 'sleep' in a queue until a port opens.
    */
    sem_wait(&port_limit); 

    // --- CRITICAL SECTION START ---
    printf("Thread %d: [SUCCESS] Port OPENED. Ports in use: (Someone is working...)\n", id);
    sleep(2); // The thread "holds" the port for 2 seconds to simulate data transfer
    // --- CRITICAL SECTION END ---

    printf("Thread %d: [RELEASE] Port CLOSED. Signaling OS...\n", id);

    /* sem_post: Increments the semaphore value. 
       This effectively "returns" the port to the pool and wakes up the next thread in line.
    */
    sem_post(&port_limit); 

    return NULL;
}

int main() {
    pthread_t threads[6]; // We will create 6 threads to fight for only 3 ports
    int ids[6];           // Array to store unique IDs so threads don't share memory for their ID

    /* sem_init params: 
       1. Address of semaphore
       2. 0 (shared between threads of this process only)
       3. 3 (The starting count/number of available ports)
    */
    sem_init(&port_limit, 0, MAX_PORTS);

    for (int i = 0; i < 6; i++) {
        ids[i] = i + 1; // Assign ID 1, 2, 3...
        // Create thread, point it to access_port function, and pass the ID address
        pthread_create(&threads[i], NULL, access_port, &ids[i]);
    }

    for (int i = 0; i < 6; i++) {
        pthread_join(threads[i], NULL); // Wait for every thread to finish before closing the program
    }

    sem_destroy(&port_limit); // Free the semaphore memory from the OS
    return 0;
}