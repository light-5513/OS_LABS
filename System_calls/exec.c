#include<stdio.h>
#include<unistd.h>
int main(){
    printf("The output is..\n");
    execl("/bin/date","ls",NULL);
    return 0;
}