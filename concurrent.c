// Include standard I/O library for printf function
#include <stdio.h>
// Include POSIX threads library for pthread functions (pthread_create, pthread_join)
#include <pthread.h>
// Include UNIX standard library for sleep function
#include <unistd.h> // For sleep()

// Function definition: runner
// void* = returns a void pointer (generic pointer type)
// (void *arg) = parameter: a generic void pointer that can hold any data type
void *runner(void *arg) {
    // Declare: a pointer to char (string) named "name"
    // (char *) = cast: converts the void pointer to char pointer
    // (char *)arg = dereference the arg and convert it to character pointer
    char *name = (char *)arg;
    
    // for loop: iterate 3 times (i = 0, 1, 2)
    // int i = 0 = initialize integer i to 0
    // i < 3 = loop continues while i is less than 3
    // i++ = increment i by 1 after each iteration
    for (int i = 0; i < 3; i++) {
        // printf = print formatted output to console
        // "%s is running...\n" = format string: %s prints string, \n prints newline
        // name = the argument to be printed in place of %s
        printf("%s is running...\n", name);
        // sleep(1) = pause execution for 1 second
        // This allows the other thread to run
        sleep(1); // Sleep to let the other thread run
    }
    // return NULL = exit the thread and return NULL pointer
    return NULL;
}

// main function: program entry point, returns int (0 for success)
int main() {
    // pthread_t = data type representing a thread
    // t1, t2 = two thread identifiers (variables to store thread IDs)
    pthread_t t1, t2;

    // pthread_create = function that creates a new thread
    // &t1 = address of thread identifier where thread ID will be stored
    // NULL = thread attributes (NULL uses default attributes)
    // runner = pointer to the function the thread will execute
    // "Thread A" = argument passed to the runner function
    pthread_create(&t1, NULL, runner, "Thread A");
    // Same as above, but creates second thread with different argument
    // &t2 = address of second thread identifier
    // "Thread B" = different argument passed to runner function
    pthread_create(&t2, NULL, runner, "Thread B");

    // pthread_join = wait for a thread to complete execution
    // t1 = thread identifier to wait for
    // NULL = we don't need the thread's return value
    pthread_join(t1, NULL);
    // Same as above, but waits for second thread
    // t2 = second thread identifier to wait for
    pthread_join(t2, NULL);

    // printf = print text to console
    // "Both threads finished!\n" = message to display
    printf("Both threads finished!\n");
    // return 0 = exit main function and program with success status
    return 0;
}