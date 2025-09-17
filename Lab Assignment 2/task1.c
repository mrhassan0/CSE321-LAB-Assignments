#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int *fib_arr=NULL;
int fib_len=0;
int *search_ind=NULL;
int num_search=0;

void *sequence_fibonacci(void *arg) {
    int n=*((int *)arg);
    fib_arr=(int *)malloc((n+1)*sizeof(int));
    if (fib_arr==NULL) {
     perror("malloc failed");
     pthread_exit(NULL); }
     
    fib_arr[0]=0;
    if (n>=1)fib_arr[1] =1;
    for (int i=2;i<=n;i++) {fib_arr[i]=fib_arr[i-1]+fib_arr[i-2];
    }
    fib_len=n+1;
    return NULL;

}

void *search_fibonacci(void *arg) {
    for (int i=0;i<num_search;i++) {
      int ind=search_ind[i];
      if (ind< 0 || ind>= fib_len) {
        printf("result of search #%d= -1\n", i+1);
        } else { printf("result of search #%d= %d\n",i+1, fib_arr[ind]);}
    }
    return NULL;
}

int main() {
    int n;
    printf("Enter the term of fibonacci sequence: ");
    scanf("%d", &n);
    pthread_t tid1;
    int *n_ptr=malloc(sizeof(int));
    *n_ptr=n;
    pthread_create(&tid1,NULL,sequence_fibonacci,n_ptr);
    pthread_join(tid1,NULL);
    free(n_ptr);
    for (int i = 0; i< fib_len; i++) {
        printf("a[%d] = %d\n",i,fib_arr[i]);
    }
    printf("How many numbers you are willing to search?: ");
    scanf("%d",&num_search);
    search_ind= (int *)malloc(num_search * sizeof(int));
    for (int i =0;i<num_search;i++) {
        printf("Enter search %d: ",i+1);
        scanf("%d",&search_ind[i]);
    }
    pthread_t tid2;
    pthread_create(&tid2, NULL,search_fibonacci,NULL);
    pthread_join(tid2,NULL);
    
    free(fib_arr);
    free(search_ind);
    
    return 0;
}
