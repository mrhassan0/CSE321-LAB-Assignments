#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main() {

    char a[200];    
    char b[100];  
    char fname[100];  
    int d;
    printf("WRITE FILE NAME LIKE ABCD.txt");
    write(1,"Enter filename:\n",sizeof("Enter filename:\n"));
    int fn = read(0,fname,sizeof(fname));
    fname[fn-1]='\0';  

    d = open(fname,O_RDWR |O_CREAT |O_APPEND,0644);
    if (d!=-1) {
        while (1) {
            write(1, "Give Input:\n", sizeof("Give Input:\n"));
            int n=read(0, a, sizeof(a));
            if (n==3 && a[0]== '-' && a[1]=='1' && a[2]=='\n') {
                break;
            }
            write(d,a,n);  
        }
        close(d);
        write(1,"Write Done______\n", sizeof("Write Done______\n"));
    } else {
        write(1,"File open failed!\n", sizeof("File open failed!\n"));
    }
    return 0;
}

