#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <errno.h>
struct shared {
    char sel[100];
    int b;
};
static void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}
int main(void) {
    printf("Execution Command in Terminal: ./p1\n\n");
    printf("Provide Your Input From Given Options:\n\n");
    printf("1. Type a to Add Money\n\n");
    printf("2. Type w to Withdraw Money\n\n");
    printf("3. Type c to Check Balance\n\n");
    int shmid =shmget(IPC_PRIVATE, sizeof(struct shared), 0600 | IPC_CREAT);
    if (shmid ==-1) die("shmget");
    struct shared *sh=(struct shared *)shmat(shmid, NULL, 0);
    if (sh == (void *)-1) die("shmat");
    int fds[2];
    if (pipe(fds) ==-1) die("pipe");
    char sel=0;
    if (scanf(" %c", &sel) !=1) {
        sel = 0;
    }
    memset(sh->sel,0,sizeof(sh->sel));
    sh->sel[0]=sel;
    sh->sel[1]='\0';
    sh->b=1000;
    printf("\nYour selection: %c\n\n", sel);
    pid_t pid=fork();
    if (pid<0) {
        die("fork");
    } else if (pid==0) {
        close(fds[0]);
        if (sh->sel[0]=='a') {
            printf("Enter amount to be added:\n\n");
            long amt;
            if (scanf("%ld", &amt) !=1) {
                printf("Adding failed, Invalid amount\n\n");
            } else if (amt>0) {
                sh->b += (int)amt;
                printf("Balance added successfully\n\n");
                printf("Updated balance after addition:\n\n");
                printf("%d\n\n", sh->b);
            } else {
                printf("Adding failed, Invalid amount\n\n");
            }
        } else if (sh->sel[0] == 'w') {
            printf("Enter amount to be withdrawn:\n\n");
            long amt;
            if (scanf("%ld", &amt) != 1) {
                printf("Withdrawal failed, Invalid amount\n\n");
            } else if (amt > 0 && amt < sh->b) {
                sh->b -= (int)amt;
                printf("Balance withdrawn successfully\n\n");
                printf("Updated balance after withdrawal:\n\n");
                printf("%d\n\n", sh->b);
            } else {
                printf("Withdrawal failed, Invalid amount\n\n");
            }
        } else if (sh->sel[0]=='c') {
            printf("Your current balance is:\n\n");
            printf("%d\n\n", sh->b);
        } else {
            printf("Invalid selection\n\n");
        }
        const char msg[]="Thank you for using\n";
        if (write(fds[1],msg,sizeof(msg)-1)<0) {
        }
        close(fds[1]);
        _exit(0);
    } else {
        close(fds[1]);
        int status=0;
        waitpid(pid, &status,0);
        char buf[256];
        ssize_t n = read(fds[0], buf, sizeof(buf)-1);
        if (n > 0) {
            buf[n]='\0';
            printf("%s", buf);
        }
        close(fds[0]);
        shmdt(sh);
        shmctl(shmid, IPC_RMID, NULL);
    }
    return 0;
}
