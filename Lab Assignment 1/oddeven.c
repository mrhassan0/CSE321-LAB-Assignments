#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc<2) return 1;
    for (int i=1; i<argc; i++) {
        int num=atoi(argv[i]);
        printf("%d is %s\n",num,(num % 2==0)?"even":"odd");
    }
    return 0;
}
