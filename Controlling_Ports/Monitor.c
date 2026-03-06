#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PORTS 3
#define NUM_THREADS 5

// --- Monitor Structure Definition ---
// A monitor encapsulates shared data and the synchronization primitives needed to protect it.
typedef struct {
    // Shared variable tracking available ports
    int available_ports;
    
    // Mutex (Mutual Exclusion) lock to ensure only one thread can check/change available_ports at a time
    pthread_mutex_t lock;
    
    // Condition variable used to put threads to sleep and wake them up when a condition changes
    pthread_cond_t port_freed_cond;
} PortMonitor;

// Global instance of our custom Monitor
PortMonitor monitor;

// Function to initialize the Monitor's variables and synchronization tools
void monitor_init(PortMonitor* m, int total_ports) {
    m->available_ports = total_ports;
    pthread_mutex_init(&m->lock, NULL);       // Initialize the mutex with default attributes
    pthread_cond_init(&m->port_freed_cond, NULL); // Initialize condition variable with default attributes
}

// Monitor method used by threads to request a port
void monitor_open_port(PortMonitor* m, int thread_id) {
    // Step 1: Acquire the lock. Only one thread can be inside the monitor at a time.
    pthread_mutex_lock(&m->lock);
    
    // Step 2: Check the condition. 
    // We use a 'while' loop (not an 'if') to protect against "spurious wakeups" 
    // (a thread waking up even if the condition isn't met).
    while (m->available_ports == 0) {
        printf("[Thread %d] No ports available. Waiting...\n", thread_id);
        
        // pthread_cond_wait does 3 things atomically (all at once):
        // 1. It temporarily unlocks the mutex (m->lock) so other threads can enter the monitor.
        // 2. It puts the current thread to sleep until another thread calls pthread_cond_signal.
        // 3. Once woken up, it automatically re-acquires the mutex lock before proceeding.
        pthread_cond_wait(&m->port_freed_cond, &m->lock);
    }
    
    // Step 3: We have the lock and there is an available port. Let's take it.
    m->available_ports--;
    printf("[Thread %d] OPENED a port. (Ports left: %d)\n", thread_id, m->available_ports);
    
    // Step 4: We are done modifying shared variables, so we release the monitor lock.
    pthread_mutex_unlock(&m->lock);
}

// Monitor method used by threads to release a port
void monitor_close_port(PortMonitor* m, int thread_id) {
    // Step 1: Acquire the lock before changing shared data
    pthread_mutex_lock(&m->lock);
    
    // Step 2: Return the port to the pool
    m->available_ports++;
    printf("[Thread %d] CLOSED a port. (Ports left: %d)\n", thread_id, m->available_ports);
    
    // Step 3: Alert waiting threads.
    // pthread_cond_signal wakes up AT LEAST ONE thread that is sleeping on this condition variable.
    pthread_cond_signal(&m->port_freed_cond);
    
    // Step 4: Release the lock so the woken-up thread can acquire it and proceed.
    pthread_mutex_unlock(&m->lock);
}
// ---------------------------------------

// Thread worker function
void* process_thread(void* arg) {
    int thread_id = *((int*)arg);

    // Call the monitor function to safely acquire a port
    monitor_open_port(&monitor, thread_id);
    
    // Simulate network activity on the opened port
    sleep(2); 
    
    // Call the monitor function to safely release the port
    monitor_close_port(&monitor, thread_id);
    
    free(arg);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    
    // Set up the monitor with 3 maximum ports
    monitor_init(&monitor, MAX_PORTS);

    // Create 5 competing threads
    for (int i = 0; i < NUM_THREADS; i++) {
        int* id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&threads[i], NULL, process_thread, id);
    }

    // Wait for all 5 threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up OS resources
    pthread_mutex_destroy(&monitor.lock);
    pthread_cond_destroy(&monitor.port_freed_cond);
    printf("All threads completed.\n");
    
    return 0;
}