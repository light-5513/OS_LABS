// Standard Input/Output library for printf
#include <stdio.h>
// Standard Library for memory allocation (malloc, free)
#include <stdlib.h>
// POSIX Threads library to create and manage threads
#include <pthread.h>
// Semaphore library to use sem_t, sem_wait, sem_post
#include <semaphore.h>
// POSIX OS API for the sleep() function
#include <unistd.h>

// Define the maximum number of simultaneous ports allowed
#define MAX_PORTS 3
// Define the number of threads (processes) trying to use a port
#define NUM_THREADS 5

// Declare a global counting semaphore variable.
// This acts as a counter for how many ports are currently available.
sem_t port_semaphore;

// This is the function that each thread will execute
void* process_thread(void* arg) {
    // Cast the void pointer argument back to an integer to get the thread ID
    int thread_id = *((int*)arg);

    printf("[Thread %d] Requesting to open a port...\n", thread_id);
    
    // sem_wait() DECREMENTS the semaphore counter.
    // If the counter is greater than 0, it decrements it and proceeds immediately.
    // If the counter is 0 (all ports are taken), the thread BLOCKS (waits) here 
    // until another thread calls sem_post() to increment the counter.
    sem_wait(&port_semaphore); 
    
    // CRITICAL SECTION STARTS HERE
    // The thread has successfully claimed a port.
    printf("[Thread %d] OPENED a port. Performing network tasks...\n", thread_id);
    
    // Simulate the thread doing work on the port for 2 seconds
    sleep(2); 
    
    printf("[Thread %d] Finished. CLOSING the port.\n", thread_id);
    // CRITICAL SECTION ENDS HERE
    
    // sem_post() INCREMENTS the semaphore counter.
    // This indicates that the thread is done and has released the port.
    // If there are other threads blocked at sem_wait(), the OS will wake one up.
    sem_post(&port_semaphore); 
    
    // Free the dynamically allocated memory for the thread ID to prevent memory leaks
    free(arg);
    
    // Thread exits
    return NULL;
}

int main() {
    // Array to hold the thread identifiers
    pthread_t threads[NUM_THREADS];
    
    // Initialize the semaphore.
    // Argument 1: Pointer to the semaphore variable
    // Argument 2: 0 means the semaphore is shared between threads of THIS process 
    //             (non-zero means shared between different processes)
    // Argument 3: The initial value of the semaphore (3 ports available)
    sem_init(&port_semaphore, 0, MAX_PORTS);

    // Loop to create our threads
    for (int i = 0; i < NUM_THREADS; i++) {
        // Dynamically allocate memory for the thread ID so each thread gets a unique pointer
        int* id = malloc(sizeof(int));
        *id = i + 1; // Assign ID from 1 to 5
        
        // Create the thread, passing process_thread as the function and 'id' as the argument
        pthread_create(&threads[i], NULL, process_thread, id);
    }

    // Loop to wait for all threads to finish their execution
    for (int i = 0; i < NUM_THREADS; i++) {
        // pthread_join blocks the main thread until the specified thread completes
        pthread_join(threads[i], NULL);
    }

    // Destroy the semaphore to free up system resources since we are done with it
    sem_destroy(&port_semaphore);
    
    printf("All threads completed.\n");
    
    return 0;
}