#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main() {
    printf("1. Parent process ID: %d\n", getpid());
    pid_t child = fork();
    if (child<0) {
        perror("fork");
        return 1;
    }
    if (child ==0) {
        printf("2. Child process ID: %d\n", getpid());
        for (int i = 0;i <3;i++) {
          pid_t grandchild = fork();
          if (grandchild<0) {
           perror("fork");
            return 1;
            }
            if (grandchild==0){
             printf("%d. Grand Child process ID: %d\n", 3+i, getpid());
             return 0;
         } else {
           waitpid(grandchild, NULL, 0);
            }
        }
        return 0;
    } else {
      waitpid(child, NULL, 0);
    }
    return 0;
}
