#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc<2) {
        printf("Usage: %s <number1> <number2> ...\n", argv[0]);
        return 1;
    }
    int n = argc - 1;
    char *args[n+2];  
    args[0] ="./sort";
    for (int i=0; i<n;i++) {
        args[i+1]=argv[i+1];
    }
    args[n+1]=NULL;
    pid_t pid=fork();
    if (pid<0) {
        perror("fork");
        return 1;
    } else if (pid==0) {
      execv(args[0],args);
      perror("execv sort");
        return 1;
    } else {
        wait(NULL);
     args[0] ="./oddeven";
      execv(args[0],args);
        perror("execv oddeven");
        return 1;
    }
}
