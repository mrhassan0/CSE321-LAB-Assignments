#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#define NUM_STUDENTS 10
#define NUM_CHAIRS 3


sem_t students_ready;    
sem_t st_ready;          
sem_t consultation_done; 
sem_t chairs;            
pthread_mutex_t mutex;   
int waiting_students=0;
int served_count =0;

void* student(void* arg) {
    int id =*(int*)arg;
    sleep(rand()% 3);  
    sem_wait(&chairs);
    pthread_mutex_lock(&mutex);
    waiting_students++;
    printf("Student %d started waiting for consultation\n",id);
    pthread_mutex_unlock(&mutex);
    sem_post(&students_ready);
    sem_wait(&st_ready);
    printf("Student %d is getting consultation\n",id);
    sleep(rand() % 2+1);
    printf("Student %d finished getting consultation and left\n",id);
    sem_post(&consultation_done);
    sem_post(&chairs);
    return NULL;
}
void* st_thread(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        if (served_count>= NUM_STUDENTS) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        pthread_mutex_unlock(&mutex);
        sem_wait(&students_ready);
        pthread_mutex_lock(&mutex);
        if (served_count>=NUM_STUDENTS) {pthread_mutex_unlock(&mutex);
            break;
        }
        if (waiting_students>0) {
            printf("A waiting student started getting consultation\n");
            waiting_students--;
            printf("Number of students now waiting: %d\n",waiting_students);
            pthread_mutex_unlock(&mutex);
            printf("ST giving consultation\n");
            sem_post(&st_ready);  
            sem_wait(&consultation_done);
            pthread_mutex_lock(&mutex);
            served_count++;
            printf("Number of served students: %d\n",served_count);
            pthread_mutex_unlock(&mutex);
        } else {
            pthread_mutex_unlock(&mutex);
        }
    }
    return NULL;
}
int main() {
    sem_init(&students_ready,0,0);
    sem_init(&st_ready,0,0);
    sem_init(&consultation_done,0,0);
    sem_init(&chairs,0,NUM_CHAIRS);
    pthread_mutex_init(&mutex,NULL);
    srand(time(NULL));
    pthread_t st;
    pthread_t students[NUM_STUDENTS];
    int ids[NUM_STUDENTS];
    pthread_create(&st,NULL, st_thread,NULL);
    for (int i = 0; i<NUM_STUDENTS;i++) {
        ids[i] = i;
        pthread_create(&students[i],NULL,student,&ids[i]);
    }
    for (int i = 0;i<NUM_STUDENTS; i++)
        pthread_join(students[i], NULL);
    sem_post(&students_ready); 
    pthread_join(st, NULL);
    sem_destroy(&students_ready);
    sem_destroy(&st_ready);
    sem_destroy(&consultation_done);
    sem_destroy(&chairs);
    pthread_mutex_destroy(&mutex);
    return 0;
}

