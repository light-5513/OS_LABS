/* Include standard I/O library for printf function */
#include <stdio.h>
/* Include pthread library for thread creation and mutex operations */
#include <pthread.h>
/* Include semaphore library for semaphore operations */
#include <semaphore.h>

/* Define buffer size constant with value 5 */
#define SIZE 5 

/* Declare integer array 'buffer' with SIZE (5) elements to store produced/consumed items */
int buffer[SIZE];
/* Declare 'in' variable initialized to 0 to track producer's write position */
int in = 0, 
/* Declare 'out' variable initialized to 0 to track consumer's read position */
out = 0; 

/* Declare 'empty' semaphore to count available empty slots in buffer */
sem_t empty, 
/* Declare 'full' semaphore to count available full slots in buffer */
full; 
/* Declare 'mutex' pthread_mutex_t variable for mutual exclusion (thread synchronization) */
pthread_mutex_t mutex; 
 
/* Function: producer takes void pointer arg, returns void pointer; produces items */
void *producer(void *arg) { 
    /* Loop: iterate from i equals 1 to 10 inclusive */
    for (int i = 1; i <= 10; i++) { 
        /* Wait: decrement empty semaphore; blocks if no empty slots available */
        sem_wait(&empty);  
        
        /* Lock: acquire mutex to ensure exclusive access to critical section */
        pthread_mutex_lock(&mutex);  
        
        /* Assign: store produced item (value i) into buffer at position 'in' */
        buffer[in] = i; 
        /* Print: output "Produced: " followed by the produced item value i */
        printf("Produced: %d\n", i);
        /* Update: increment 'in' position, wrap around using modulo SIZE */
        in = (in + 1) % SIZE;  
          
        /* Unlock: release mutex to allow other threads to access critical section */
        pthread_mutex_unlock(&mutex);  
        /* Signal: increment full semaphore; indicates a new full slot is available */
        sem_post(&full); 
    } 
    /* Return: exit producer thread function returning NULL pointer */
    return NULL;
} 

/* Function: consumer takes void pointer arg, returns void pointer; consumes items */
void *consumer(void *arg) { 
    /* Loop: iterate from i equals 1 to 10 inclusive */
    for (int i = 1; i <= 10; i++) { 
        /* Wait: decrement full semaphore; blocks if no full slots available */
        sem_wait(&full);    
        
        /* Lock: acquire mutex to ensure exclusive access to critical section */
        pthread_mutex_lock(&mutex); 
        
        /* Print: output "Consumed: " followed by the item at buffer[out] position */
        printf("Consumed: %d\n", buffer[out]);  
        /* Update: increment 'out' position, wrap around using modulo SIZE */
        out = (out + 1) % SIZE;  
        
        /* Unlock: release mutex to allow other threads to access critical section */
        pthread_mutex_unlock(&mutex); 
        /* Signal: increment empty semaphore; indicates a new empty slot is available */
        sem_post(&empty); 
    } 
    /* Return: exit consumer thread function returning NULL pointer */
    return NULL;
} 

/* Function: main entry point of program; returns integer status code */
int main() { 
    /* Declare: 'p' pthread_t variable for producer thread identifier */
    pthread_t p, 
    /* Declare: 'c' pthread_t variable for consumer thread identifier */
    c; 
    
    /* Initialize: empty semaphore with initial count equal to SIZE (5) empty slots */
    sem_init(&empty, 0, SIZE); 
    /* Initialize: full semaphore with initial count 0 (no full slots initially) */
    sem_init(&full, 0, 0);  
    /* Initialize: mutex with default attributes (NULL) for thread synchronization */
    pthread_mutex_init(&mutex, NULL);  
    
    /* Create: producer thread 'p' executing producer function with no arguments */
    pthread_create(&p, NULL, producer, NULL);  
    /* Create: consumer thread 'c' executing consumer function with no arguments */
    pthread_create(&c, NULL, consumer, NULL); 
    
    /* Join: wait for producer thread 'p' to complete execution */
    pthread_join(p, NULL); 
    /* Join: wait for consumer thread 'c' to complete execution */
    pthread_join(c, NULL); 
    
    /* Destroy: deallocate and cleanup empty semaphore resources */
    sem_destroy(&empty);
    /* Destroy: deallocate and cleanup full semaphore resources */
    sem_destroy(&full);
    /* Destroy: deallocate and cleanup mutex resources */
    pthread_mutex_destroy(&mutex);
    
    /* Return: exit main function returning 0 indicating successful program completion */
    return 0; 
}