#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

typedef enum {WORKING,WAITING,DONE}WorkerStatus;

WorkerStatus stats[100];

sem_t sem;
pthread_mutex_t mutex=PTHREAD_MUTEX_INITIALIZER;



void * workermutex(void*arg){

    int id=*(int*)arg;
    stats[id]=WAITING;
    pthread_mutex_lock(&mutex);
    stats[id]=WORKING;
    for(int i=0;i<3;i++){
        sleep(1);
        
    }
     stats[id]=DONE;
    pthread_mutex_unlock(&mutex);
   

}


void * workersem(void*arg){
    int id=*(int *)arg;
    stats[id]=WAITING;
    sem_wait(&sem);
    stats[id]=WORKING;
    for(int i=0;i<3;i++){
        sleep(1);
        
    }
     stats[id]=DONE;
    sem_post(&sem);
   

}




void print(int num){
 {
    int allDone = 0;
    while (!allDone) {
        allDone = 1;
        for (int i = 0; i < num; i++) {
            const char* status;
            if (stats[i] == WAITING) status = "WAITING";
            else if (stats[i] == WORKING) status = "WORKING";
            else status = "DONE";

            printf("Worker-%d: %s\n", i+1, status);

            if (stats[i] != DONE) {
                allDone = 0;
            }
        }
        printf("-----\n");
        sleep(1);
    }
}
}




void runmutexdem(int num){
    pthread_t threads[num];
    int ids[num];
    for(int i=0;i<num;i++){
        ids[i]=i;
        pthread_create(&threads[i],NULL,workermutex,&ids[i]);
    }

    print(num);

    for(int i=0;i<num;i++){
        pthread_join(threads[i],NULL);
    }

}

void runsemdemo(int num){
pthread_t threads[num];
    int ids[num];
    sem_init(&sem,0,3);
     for(int i=0;i<num;i++){
        ids[i]=i;
        pthread_create(&threads[i],NULL,workersem,&ids[i]);
    }
     print(num);

    for(int i=0;i<num;i++){
        pthread_join(threads[i],NULL);
    }
    sem_destroy(&sem);
}

int main(){
    int totalworkers;
    printf("Enter total number of workers\n");
    scanf("%d",&totalworkers);
    while(1){
        printf("Enter 1 for mutex\n");
        printf("Enter 2 for semaphore\n");
        printf("Enter 3 to exit\n");

        int choice;
        scanf("%d",&choice);

        if(choice==1){
            runmutexdem(totalworkers);
        }
        else if(choice==2){
            runsemdemo(totalworkers);
        }
        else{
            break;
        }

    }
}
























































// #include <stdio.h>
// #include <stdlib.h>
// #include <pthread.h>
// #include <unistd.h>
// #include <semaphore.h>

// typedef enum { WAITING, WORKING, DONE } WorkerStatus;

// #define MAX_WORKERS 100

// // Global for simplicity
// WorkerStatus workerStatus[MAX_WORKERS];
// pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
// sem_t sem;

// int totalWorkers;

// // Worker function for Mutex
// void* workerMutex(void* arg) {
//     int id = *(int*)arg;
//     workerStatus[id] = WAITING;

//     pthread_mutex_lock(&mutex);
//     workerStatus[id] = WORKING;
//     for (int i = 0; i < 3; i++) {
//         sleep(1);
//     }
//     workerStatus[id] = DONE;
//     pthread_mutex_unlock(&mutex);

//     return NULL;
// }

// // Worker function for Semaphore
// void* workerSemaphore(void* arg) {
//     int id = *(int*)arg;
//     workerStatus[id] = WAITING;

//     sem_wait(&sem);
//     workerStatus[id] = WORKING;
//     for (int i = 0; i < 3; i++) {
//         sleep(1);
//     }
//     workerStatus[id] = DONE;
//     sem_post(&sem);

//     return NULL;
// }

// // Monitor function
// void monitorStatus(int num) {
//     int allDone = 0;
//     while (!allDone) {
//         allDone = 1;
//         for (int i = 0; i < num; i++) {
//             const char* status;
//             if (workerStatus[i] == WAITING) status = "WAITING";
//             else if (workerStatus[i] == WORKING) status = "WORKING";
//             else status = "DONE";

//             printf("Worker-%d: %s\n", i+1, status);

//             if (workerStatus[i] != DONE) {
//                 allDone = 0;
//             }
//         }
//         printf("-----\n");
//         sleep(1);
//     }
// }

// void runMutexDemo(int num) {
//     pthread_t threads[num];
//     int ids[num];

//     for (int i = 0; i < num; i++) {
//         ids[i] = i;
//         pthread_create(&threads[i], NULL, workerMutex, &ids[i]);
//     }

//     monitorStatus(num);

//     for (int i = 0; i < num; i++) {
//         pthread_join(threads[i], NULL);
//     }
// }

// void runSemaphoreDemo(int num) {
//     pthread_t threads[num];
//     int ids[num];

//     sem_init(&sem, 0, 3); // 3 workers allowed

//     for (int i = 0; i < num; i++) {
//         ids[i] = i;
//         pthread_create(&threads[i], NULL, workerSemaphore, &ids[i]);
//     }

//     monitorStatus(num);

//     for (int i = 0; i < num; i++) {
//         pthread_join(threads[i], NULL);
//     }

//     sem_destroy(&sem);
// }

// int main() {
//     printf("Enter number of Workers: ");
//     scanf("%d", &totalWorkers);

//     while (1) {
//         printf("----Menu---\n");
//         printf("1. Using Mutex (1 worker at a time)\n");
//         printf("2. Using Semaphore (3 workers at a time)\n");
//         printf("3. Exit\n");
//         printf("----------\n");

//         int choice;
//         scanf("%d", &choice);

//         if (choice == 1) {
//             runMutexDemo(totalWorkers);
//         } else if (choice == 2) {
//             runSemaphoreDemo(totalWorkers);
//         } else if (choice == 3) {
//             break;
//         } else {
//             printf("Invalid choice, try again\n");
//         }
//     }

//     return 0;
// }