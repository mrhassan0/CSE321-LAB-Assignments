#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t a, b, c, d;
    pid_t original_parent_pid=getpid();
    a = fork();
    b = fork();
    c = fork();
    pid_t newpid=getpid();
    d=-1;
    if (newpid % 2==1) {
        d=fork();
        if (d<0) {
            perror("fork");
            exit(1);
        }
    }
    int count=1; 
    int status;
    pid_t wpid;
    while (wpid=wait(&status)){
        if (wpid==-1) {
            break;
        }
        count+=(status >> 8);
    }
    if (getpid()==original_parent_pid) {
        printf("Total processes created: %d\n",count);
    } else {
        exit(count);
    }
    return 0;
}


