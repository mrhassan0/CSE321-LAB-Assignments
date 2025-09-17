#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <errno.h>
struct msg {
    long type;
    char txt[6];
};
static void die(const char *s) {
    perror(s);
    exit(EXIT_FAILURE);
}
static void safe_copy6(char dst[6], const char *src) {
    size_t n=strlen(src);
    if (n>6) n= 6;
    memcpy(dst, src, n);
    if (n<6) memset(dst+n,0, 6- n);
}
static void print_txt6(const char txt[6]) {
    size_t n = 6;
    for (size_t i = 0; i < 6; ++i) {
        if (txt[i] == '\0') { n = i; break;}
    }
    printf("%.*s", (int)n, txt);
}
int main(void) {
    int mq=msgget(IPC_PRIVATE,0600 | IPC_CREAT);
    if (mq==-1) die("msgget");
    const long T_LOGIN_TO_OTP =1;
    const long T_OTP_TO_LOGIN =2;
    const long T_OTP_TO_MAIL=3;
    const long T_MAIL_TO_LOGIN=4;
    printf("Execution Command in Terminal: ./p1\n\n");
    printf("Please enter the workspace name:\n\n");
    char ws_input[64];
    if (!fgets(ws_input, sizeof(ws_input), stdin)) {
        printf("Invalid workspace name\n\n");
        msgctl(mq,IPC_RMID,NULL);
        return 0;
    }
    size_t len = strlen(ws_input);
    if (len && ws_input[len-1] == '\n') ws_input[len-1] = '\0';
    if (strcmp(ws_input, "cse321") != 0) {
        printf("Invalid workspace name\n\n");
        msgctl(mq, IPC_RMID, NULL);
        return 0;
    }
    struct msg m;
    m.type = T_LOGIN_TO_OTP;
    safe_copy6(m.txt, "cse321");
    if (msgsnd(mq, &m, sizeof(m.txt), 0)==-1) die("msgsnd login->otp");
    printf("Workspace name sent to otp generator from log in: ");
    print_txt6(m.txt);
    printf("\n\n");
    pid_t otp=fork();
    if (otp<0) die("fork");
    if (otp==0) {
        struct msg rcv;
        if (msgrcv(mq, &rcv, sizeof(rcv.txt), T_LOGIN_TO_OTP, 0)==-1) die("msgrcv otp<-login");
        printf("OTP generator received workspace name from log in: ");
        print_txt6(rcv.txt);
        printf("\n\n");
        int otp_val = (int)(getpid()%100000); 
        char otp_str[6];
        snprintf(otp_str, sizeof(otp_str), "%d", otp_val);
        struct msg to_login, to_mail;
        to_login.type = T_OTP_TO_LOGIN;
        memset(to_login.txt, 0, sizeof(to_login.txt));
        safe_copy6(to_login.txt, otp_str);
        if (msgsnd(mq, &to_login, sizeof(to_login.txt), 0)==-1) die("msgsnd otp->login");
        printf("OTP sent to log in from OTP generator: ");
        print_txt6(to_login.txt);
        printf("\n");
        to_mail.type = T_OTP_TO_MAIL;
        memcpy(to_mail.txt, to_login.txt, sizeof(to_login.txt));
        if (msgsnd(mq, &to_mail, sizeof(to_mail.txt), 0) == -1) die("msgsnd otp->mail");
        printf("OTP sent to mail from OTP generator: ");
        print_txt6(to_mail.txt);
        printf("\n");
        pid_t mail = fork();
        if (mail < 0) die("fork mail");
        if (mail == 0) {
            struct msg from_otp;
            if (msgrcv(mq, &from_otp, sizeof(from_otp.txt), T_OTP_TO_MAIL, 0) == -1) die("msgrcv mail<-otp");
            printf("\nMail received OTP from OTP generator: ");
            print_txt6(from_otp.txt);
            printf("\n\n");
            struct msg back_to_login;
            back_to_login.type = T_MAIL_TO_LOGIN;
            memcpy(back_to_login.txt, from_otp.txt, sizeof(back_to_login.txt));
            if (msgsnd(mq, &back_to_login, sizeof(back_to_login.txt), 0) == -1) die("msgsnd mail->login");
            printf("OTP sent to log in from mail: ");
            print_txt6(back_to_login.txt);
            printf("\n");
            _exit(0);
        } else {
            int st = 0;
            waitpid(mail, &st, 0);
            _exit(0);
        }
    } else {
        int st=0;
        waitpid(otp, &st, 0);
        struct msg from_otp, from_mail;
        if (msgrcv(mq, &from_otp, sizeof(from_otp.txt), T_OTP_TO_LOGIN, 0) == -1) die("msgrcv login<-otp");
        printf("\nLog in received OTP from OTP generator: ");
        print_txt6(from_otp.txt);
        printf("\n\n");
        if (msgrcv(mq, &from_mail, sizeof(from_mail.txt), T_MAIL_TO_LOGIN, 0) == -1) die("msgrcv login<-mail");
        printf("Log in received OTP from mail: ");
        print_txt6(from_mail.txt);
        printf("\n\n");
        if (memcmp(from_otp.txt, from_mail.txt, sizeof(from_otp.txt)) == 0) {
            printf("OTP Verified\n\n");
        } else {
            printf("OTP Incorrect\n\n");
        }
        msgctl(mq,IPC_RMID, NULL);
    }
    return 0;
}
