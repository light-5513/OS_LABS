#include<stdio.h>
#include<unistd.h>

int main(){
    printf("Before Fork..\n");
    fork();
    fork();
    printf("After fork..\n");
}