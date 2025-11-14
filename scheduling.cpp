#include <bits/stdc++.h>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority;
    int remaining;
};

// FCFS Scheduling
void FCFS(vector<Process> procs) {
    sort(procs.begin(), procs.end(), [](Process a, Process b){ return a.arrival < b.arrival; });
    int time = 0;
    cout << "\nFCFS Scheduling:\n";
    cout << "PID\tArrival\tBurst\tStart\tFinish\tWaiting\n";
    for(auto p: procs) {
        int start = max(time, p.arrival);
        int finish = start + p.burst;
        int waiting = start - p.arrival;
        time = finish;
        cout << p.pid << "\t" << p.arrival << "\t" << p.burst << "\t" << start << "\t" << finish << "\t" << waiting << "\n";
    }
}

// SJF Preemptive (Shortest Remaining Time First)
void SJF(vector<Process> procs) {
    int n = procs.size(), completed = 0, time = 0;
    vector<int> remaining(n);
    for(int i=0;i<n;i++) remaining[i] = procs[i].burst;

    cout << "\nSJF Preemptive Scheduling:\n";
    cout << "PID\tArrival\tBurst\tFinish\tWaiting\n";

    while(completed < n){
        int idx = -1;
        int minRem = INT_MAX;
        for(int i=0;i<n;i++){
            if(procs[i].arrival <= time && remaining[i]>0 && remaining[i]<minRem){
                minRem = remaining[i];
                idx = i;
            }
        }
        if(idx==-1){ time++; continue; }
        remaining[idx]--;
        time++;
        if(remaining[idx]==0){
            int waiting = time - procs[idx].arrival - procs[idx].burst;
            cout << procs[idx].pid << "\t" << procs[idx].arrival << "\t" << procs[idx].burst << "\t" << time << "\t" << waiting << "\n";
            completed++;
        }
    }
}

// Priority Scheduling (Non-Preemptive)
void PriorityScheduling(vector<Process> procs){
    int n = procs.size(), time = 0, completed = 0;
    vector<bool> done(n,false);
    cout << "\nPriority Non-Preemptive Scheduling:\n";
    cout << "PID\tArrival\tBurst\tPriority\tStart\tFinish\tWaiting\n";

    while(completed < n){
        int idx=-1;
        int highest = INT_MAX;
        for(int i=0;i<n;i++){
            if(!done[i] && procs[i].arrival <= time && procs[i].priority<highest){
                highest = procs[i].priority;
                idx = i;
            }
        }
        if(idx==-1){ time++; continue; }
        int start = max(time, procs[idx].arrival);
        int finish = start + procs[idx].burst;
        int waiting = start - procs[idx].arrival;
        time = finish;
        done[idx] = true;
        completed++;
        cout << procs[idx].pid << "\t" << procs[idx].arrival << "\t" << procs[idx].burst << "\t" << procs[idx].priority
             << "\t\t" << start << "\t" << finish << "\t" << waiting << "\n";
    }
}

// Round Robin
void RoundRobin(vector<Process> procs, int quantum){
    int n = procs.size(), time = 0, completed = 0;
    queue<int> q;
    vector<int> remaining(n), lastTime(n,0);
    vector<bool> inQueue(n,false);
    for(int i=0;i<n;i++) remaining[i]=procs[i].burst;

    cout << "\nRound Robin Scheduling (Quantum="<<quantum<<"):\n";
    cout << "Execution order (PID at each step):\n";

    q.push(0); inQueue[0]=true;
    while(completed < n){
        if(q.empty()){
            for(int i=0;i<n;i++)
                if(remaining[i]>0 && procs[i].arrival<=time && !inQueue[i]) {q.push(i); inQueue[i]=true; break;}
            if(q.empty()){ time++; continue;}
        }

        int idx = q.front(); q.pop();
        int t = min(quantum, remaining[idx]);
        cout << "P"<<procs[idx].pid<<" ";
        remaining[idx] -= t;
        time += t;

        // Push new arrived processes
        for(int i=0;i<n;i++){
            if(!inQueue[i] && remaining[i]>0 && procs[i].arrival<=time){q.push(i); inQueue[i]=true;}
        }

        if(remaining[idx]>0) q.push(idx);
        else completed++;
    }
    cout << "\n";
}

int main(){
    vector<Process> procs = {
        {1, 0, 8, 2, 8},
        {2, 1, 4, 1, 4},
        {3, 2, 9, 3, 9},
        {4, 3, 5, 2, 5}
    };

    FCFS(procs);
    SJF(procs);
    PriorityScheduling(procs);
    RoundRobin(procs, 3); // Quantum = 3

    return 0;
}
