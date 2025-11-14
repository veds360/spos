// #include<iostream>
// #include<iomanip>
// #include<bits/stdc++.h>
// using namespace std;

// class Memory{

//     int *blocks;
//     int * process;
//     int * flags;
//     int bsize;
//     int psize;
//     public:

//     void input(){
//         cout<<"Enter number of memory blocks\n";
//         cin>>bsize;
//         cout<<"Enter number of process\n";
//         cin>>psize;

//         blocks=new int[bsize];
//         process=new int[psize];

//         for(int i=0;i<bsize;i++){
//             cout<<"Enter size of block\n";
//             cin>>blocks[i];
//         }

//         for(int i=0;i<psize;i++){
//             cout<<"Enter size of process\n";
//             cin>>process[i];
//         }

//     }

//     void first(){
//         flags=new int[bsize];

//         for(int i=0;i<bsize;i++){
//             flags[i]=0;
//         }

//         unordered_map<int,int>mp;

//         for(int i=0;i<psize;i++){
//             for(int j=0;j<bsize;j++){
//                 if(blocks[j]>=process[i] && flags[j]!=1){
//                     mp[i]=j;
//                     flags[j]=1;
//                     break;
//                 }
//             }
//         }
//         cout<<"Process id"<<setw(15)<<"Process size"<<setw(25)<<"Alocated block size"<<setw(20)<<"Wastage\n";
//         for(auto it:mp){
//             cout<<it.first<<setw(20)<<process[it.first]<<setw(20)<<blocks[it.second]<<setw(20)<<blocks[it.second]-process[it.first]<<endl;
//         }
//     }


//     void best(){
//         flags=new int[bsize];
//         for(int i=0;i<bsize;i++){
//             flags[i]=0;
//         }

//         unordered_map<int,int>mp;
//         int wastage=INT_MAX;
//         for(int i=0;i<psize;i++){
//             wastage=INT_MAX;
//             int bes=-1;
//             for(int j=0;j<bsize;j++){
//                 if(blocks[j]>=process[i] && flags[j]!=1){
//                     if(wastage>blocks[j]-process[i]){
//                         bes=j;
//                         wastage=blocks[j]-process[i];
//                     }
//                 }
//             }
//             mp[i]=bes;
//             flags[bes]=1;

           
//         }
//  cout<<"Process id"<<setw(15)<<"Process size"<<setw(25)<<"Alocated block size"<<setw(20)<<"Wastage\n";
//         for(auto it:mp){
//             cout<<it.first<<setw(20)<<process[it.first]<<setw(20)<<blocks[it.second]<<setw(20)<<blocks[it.second]-process[it.first]<<endl;
//         }
//     }



//     void worst(){
//         flags=new int[bsize];
//         for(int i=0;i<bsize;i++){
//             flags[i]=0;
//         }

//         int wastage;
//         int wos;
//         unordered_map<int,int>mp;
//         for(int i=0;i<psize;i++){
//             wastage=INT_MIN;
//             wos=-1;
//             for(int j=0;j<bsize;j++){
//                 if(blocks[j]>=process[i] && flags[j]!=1){
//                     if(wastage<blocks[j]-process[i]){
//                         wastage=blocks[j]-process[i];
//                         wos=j;
//                     }
//                 }
//             }
//             mp[i]=wos;
//             flags[wos]=1;
//         }

//         cout<<"Process id"<<setw(15)<<"Process size"<<setw(25)<<"Alocated block size"<<setw(20)<<"Wastage\n";
//         for(auto it:mp){
//             cout<<it.first<<setw(20)<<process[it.first]<<setw(20)<<blocks[it.second]<<setw(20)<<blocks[it.second]-process[it.first]<<endl;
//         }

//     }

//     void next(){
//         flags=new int[bsize];
//         for(int i=0;i<bsize;i++){
//             flags[i]=0;
//         }
//         int ptr=0;
//         unordered_map<int,int>mp;
//         for(int i=0;i<psize;i++){
//             for(int j=ptr;j<bsize;j++){
//                 if(blocks[j]-process[i]>=0 && flags[j]!=1){
//                     flags[j]=1;
//                     ptr=j+1;
//                     mp[i]=j;
//                     break;
//                 }
//             }
//         }

//         cout<<"Process id"<<setw(15)<<"Process size"<<setw(25)<<"Alocated block size"<<setw(20)<<"Wastage\n";
//         for(auto it:mp){
//             cout<<it.first<<setw(20)<<process[it.first]<<setw(20)<<blocks[it.second]<<setw(20)<<blocks[it.second]-process[it.first]<<endl;
//         }
//     }



// };





// int main(){
//     Memory obj;
//     obj.input();
//     // obj.first();
//     // cout<<"-----------------------------\n";
//     // obj.best();
//     // cout<<"-----------------------------\n";
//     obj.next();
// }









// #include<iostream>
// #include<iomanip>
// #include<bits/stdc++.h>

// using namespace std;

// void print(){
//     int x=1;
// }

// void simulate(int frames,string strat,vector<int>ref){
//     vector<int>frame;
//     queue<int>fifo;
//     int hits=0;
//     int faults=0;
//     for(int i=0;i<ref.size();i++){
//         cout<<ref[i]<<" ";
//         bool ishit=false;
//         for(int j=0;j<frame.size();j++){
//             if(frame[j]==ref[i]){
                
//                 ishit=true;

//                 if(strat=="LRU" || strat=="MRU"){
//                     frame.erase(frame.begin()+j);
//                     frame.push_back(ref[i]);
//                 }
//                 break;

//             }
//         }

//         if(ishit){
//             print();
//             cout<<"HIT\n";
//             hits++;
//         }
//         else{
//             cout<<"FAULT\n";
//             faults++;
//             if(frame.size()<frames){
//                 frame.push_back(ref[i]);
//                 if(strat=="FIFO"){
//                     fifo.push(ref[i]);
//                 }
//             }

//             else{
//                 if(strat=="LRU"){
//                     frame.erase(frame.begin());
//                 }
//                 else if(strat=="MRU"){
//                     frame.pop_back();
//                 }
//                 else{
//                     frame.erase(frame.begin());
//                 }
//                 frame.push_back(ref[i]);
//             }
//             print();
//         }
//     }
//     cout<<hits<<endl;
//     cout<<faults<<endl;
// }


// int main(){
//     int nf;
//     cout<<"Enter number of frames\n";
//     cin>>nf;
//     cout<<"Enter length of reference string\n";
//     int len;
//     cin>>len;
//     vector<int>ref(len,0);
//     cout<<"Enter pages one by one\n";
//     for(int i=0;i<len;i++){
//         cout<<"Enter page\n";
//         cin>>ref[i];
//     }

//     string Strat;
//     cout<<"Enter strategy\n";
//     cin>>Strat;

//     simulate(nf,Strat,ref);

//     // vector<int>v={1,2,3,4};
//     // v.erase(v.begin()+1);
//     // for(int i=0;i<v.size();i++){
//     //     cout<<v[i]<<" ";
//     // }
// }


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

typedef enum {WAITING,WORKING,DONE} WorkerStatus;

int totalWorkers;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
sem_t sem;




WorkerStatus status[100];

void * workermut(void*arg){
    int id=*(int*)arg;
    status[id]=WAITING;

    pthread_mutex_lock(&mutex);
    for(int i=0;i<3;i++){
        sleep(1);
        status[id]=WORKING;
    }
    pthread_mutex_unlock(&mutex);

    status[id]=DONE;

}

void * workersem(void*arg){
    int id=*(int*)arg;
      sem_wait(&sem);
    status[id] = WORKING;
    for (int i = 0; i < 3; i++) {
        sleep(1);
    }
    status[id] = DONE;
    sem_post(&sem);

    return NULL;
}

void runmutexdemo(int num){
    pthread_t threads[num];
    int ids[num];

    for(int i=0;i<num;i++){
        ids[i]=i;
        pthread_create(&threads[i],NULL,workermut,&ids[i]);
    }

    printt(num);

    for(int i=0;i<num;i++){
        pthread_join(threads[i],NULL);
    }



}



void printt(int num){

    int allDone = 0;
    while (!allDone) {
        allDone = 1;
        for (int i = 0; i < num; i++) {
            const char* status;
            if (status[i] == WAITING) status = "WAITING";
            else if (status[i] == WORKING) status = "WORKING";
            else status = "DONE";

            printf("Worker-%d: %s\n", i+1, status);

            if (status[i] != DONE) {
                allDone = 0;
            }
        }
        printf("-----\n");
        sleep(1);
    }

}
void runsemdemo(int num){

    pthread_t threads[num];
    int ids[num];

     sem_init(&sem, 0, 3);

     for(int i=0;i<num;i++){
        ids[i]=i;
        pthread_create(&threads[i],NULL,workersem,&ids[i]);
     }

     printt(num);

     for(int i=0;i<num;i++){
        pthread_join(threads[i],NULL);
     }

     sem_destroy(&sem);


}


int main(){
    printf("Enter number of workers\n");
    scanf("%d",&totalWorkers);
    int choice;
    while(true){
        printf("Enter 1 for mutex\n");
        printf("Enter 2 for semaphore\n");
        printf("Enter 3 to exit\n");

        scanf("%d",choice);

        if(choice==1){
            runmutexdemo(totalWorkers);
        }
        else if(choice==2){
            runsemdemo(totalWorkers);
        }
        else{
            break;
        }
    }
}