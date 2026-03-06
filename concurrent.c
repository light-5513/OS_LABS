#include <stdio.h>
#include <pthread.h>
#include <unistd.h> // For sleep()

// Function that the threads will run
void *runner(void *arg) {
    char *name = (char *)arg;
    
    for (int i = 0; i < 3; i++) {
        printf("%s is running...\n", name);
        sleep(1); // Sleep to let the other thread run
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;

    // Create two threads
    pthread_create(&t1, NULL, runner, "Thread A");
    pthread_create(&t2, NULL, runner, "Thread B");

    // Wait for them to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Both threads finished!\n");
    return 0;
}