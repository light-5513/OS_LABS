#include<stdio.h>
#include<sys/types.h>
#include<unistd.h>
int main(){
    pid_t my_pid;
    my_pid=getpid();
    printf("The new process is created and the PID is: %d\n",my_pid);
}