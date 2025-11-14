#include<bits/stdc++.h>
using namespace std;

class Process{
    public:
    int pid;
    int arrival;
    int burst;
    int priority;
    int remaining;


};



void fcfs(vector<Process>vec){
    sort(vec.begin(),vec.end(),[](Process a,Process b){return a.arrival<b.arrival;});
    int time=0;
    cout<<"PID\t"<<"Arrival\t"<<"Start\t"<<"Finish\t"<<"Waiting\n";
    for(int i=0;i<vec.size();i++){
        int start=max(time,vec[i].arrival);
        int finish=start+vec[i].burst;
        int waiting=start-vec[i].arrival;
        time=finish;
        cout<<vec[i].pid<<"\t "<<vec[i].arrival<<"\t "<<start<<"\t "<<finish<<"\t "<<waiting<<"\n";
    }
}


void priority(vector<Process>vec){
    int n=vec.size();
    vector<int>done(n,0);
    int completed=0;
    int idx=-1;
    int priority=INT_MAX;
    int time=0;
    cout<<"PID\t"<<"Arrival\t"<<"Start\t"<<"Finish\t"<<"Waiting\n";
    while(completed<n){
          idx=-1;
     priority=INT_MAX;
    for(int i=0;i<n;i++){
        if(done[i]==0 && vec[i].arrival<=time && vec[i].priority<=priority){
            idx=i;
            priority=vec[i].priority;
        }
    }
    if(idx==-1){
        time++;
        continue;
    }
    else{
        done[idx]=1;
        completed++;
        int start=max(time,vec[idx].arrival);
        int finish=start+vec[idx].burst;
        int waiting=start-vec[idx].arrival;
        time=finish;
        cout<<vec[idx].pid<<"\t "<<vec[idx].arrival<<"\t "<<start<<"\t "<<finish<<"\t "<<waiting<<"\n";
    }
    }
}


void sjf(vector<Process>vec){
    int completed=0;
    int n=vec.size();
    vector<int>done(n,0);
    vector<int>remaining(n,0);
    for(int i=0;i<n;i++){
        remaining[i]=vec[i].burst;
    }
    int time=0;
    int idx=-1;
    int mint=INT_MAX;
    while(completed<n){
         idx=-1;
          mint=INT_MAX;
        for(int i=0;i<n;i++){
            if(done[i]==0 && time>=vec[i].arrival && mint>=remaining[i]){
                idx=i;
                mint=remaining[i];
            }
        }

        if(idx==-1){
            time++;
            continue;
        }
        else{
            remaining[idx]--;
            time++;
            if(remaining[idx]==0){
                completed++;
                int waiting = time - vec[idx].arrival - vec[idx].burst;
            cout << vec[idx].pid << "\t" << vec[idx].arrival << "\t" << vec[idx].burst << "\t" << time << "\t" << waiting << "\n";
            }
        }
    }
}


void RR(vector<Process>vec,int quantum){
    int n=vec.size();
    vector<int>remaining(n,0);
    for(int i=0;i<n;i++){
        remaining[i]=vec[i].burst;
    }
    queue<int>q;
    vector<int>inQ(n,0);
    int completed=0;
    int time=0;
    while(completed<n){
        for(int i=0;i<n;i++){
            if(remaining[i]>0 && inQ[i]==0 && time>=vec[i].arrival){
                q.push(i);
                inQ[i]=1;
            }
        }

        if(q.empty()){
            time++;
            continue;
        }
        else{
            int curr=q.front();
            q.pop();
            inQ[curr]=0;
            int diff=min(quantum,remaining[curr]);
            time+=diff;
            remaining[curr]-=diff;
            cout<<"PID\t"<<vec[curr].pid<<"\t"<<remaining[curr]<<endl;
            if(remaining[curr]>0){
                q.push(curr);
                inQ[curr]=1;
            }
            else{
                completed++;
            }
        }
    }
}



int main(){
    vector<Process> procs = {
        {1, 0, 8, 2, 8},
        {2, 0, 4, 1, 4},
        {3, 0, 9, 3, 9},
        {4, 0 , 5, 2, 5}
    };

    RR(procs,3);
}





