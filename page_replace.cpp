#include <iostream>
#include <vector>
#include <queue>      
#include <string>
#include <iomanip>   
#include <algorithm>  

using namespace std;

enum Strategy { LRU, MRU, FIFO };

void print_frames(const vector<int>& frames) {
    cout << "[";
    for (int i = 0; i < frames.size(); ++i) {
        cout << frames[i];
        if (i < frames.size() - 1) { 
            cout << ", ";
        }
    }
    cout << "]";
}

void simulate(const vector<int>& referenceString, int numFrames, Strategy strat) {
    vector<int> frames;      
    queue<int> fifoQueue;  
    int pageFaults = 0;
    int hits = 0;

    string strat_str;
    if (strat == LRU) strat_str = "LRU";
    else if (strat == MRU) strat_str = "MRU";
    else strat_str = "FIFO";

    cout << "\n--- " << strat_str << " Simulation ---\n\n";
    
    cout << left << setw(10) << "Page" << setw(25) << "Frames" << setw(12) << "Status" << endl;
    cout << "-----------------------------------------------" << endl;

   
    for (int page : referenceString) {
        
       
        bool isHit = false;
       
        for (int i = 0; i < frames.size(); ++i) {
            if (frames[i] == page) {
                isHit = true;
                
              
                if (strat == LRU || strat == MRU) {
                    frames.erase(frames.begin() + i); 
                    frames.push_back(page);  
                }
               
                break; 
            }
        }

        cout << left << setw(10) << page;

        if (isHit) {
           
            hits++;
            print_frames(frames);
            cout << setw(12) << "HIT" << endl;

        } else {
           
            pageFaults++;
            int victim = -1; 

            if (frames.size() < numFrames) {
               
                frames.push_back(page); 
                if (strat == FIFO) {
                    fifoQueue.push(page); 
                }
            } else {
               
                if (strat == LRU) {
                    victim = frames.front();
                    frames.erase(frames.begin()); 
                
                } else if (strat == MRU) {
                    victim = frames.back();  
                    frames.pop_back();       
                
                } else {
                    victim = fifoQueue.front(); 
                    fifoQueue.pop();            
                    
                   
                    for (int i = 0; i < frames.size(); ++i) {
                        if (frames[i] == victim) {
                            frames.erase(frames.begin() + i);
                            break; 
                        }
                    }
                    fifoQueue.push(page); 
                }
                
                
                frames.push_back(page);
            }
            
          
            print_frames(frames);
            cout << setw(12) << "FAULT" << endl;
        }
    }

   
    cout << "\n--- Summary ---\n";
    cout << "Total Page Faults: " << pageFaults << endl;
    cout << "Total Hits: " << hits << endl;
    
  
    cout << fixed << setprecision(2);
    cout << "Hit Ratio: " << (double)hits / referenceString.size() << endl;
    cout << "Fault Ratio: " << (double)pageFaults / referenceString.size() << endl;
}

int main() {
    int numFrames, n;
    cout << "Enter number of frames: ";
    cin >> numFrames;

    cout << "Enter length of reference string: ";
    cin >> n;

    vector<int> referenceString(n); 
    cout << "Enter reference string (space separated): " << endl;
    for (int i = 0; i < n; i++) {
        cin >> referenceString[i];
    }

    while (true) {
        cout << "\nChoose Page Replacement Strategy:\n";
        cout << "1. LRU" << endl;
        cout << "2. MRU" << endl;
        cout << "3. FIFO" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter choice [1-4]: ";
        
        int choice;
        cin >> choice;
        if (choice == 4) break;

        Strategy strat;
        switch (choice) {
            case 1: strat = LRU; break;
            case 2: strat = MRU; break;
            case 3: strat = FIFO; break;
            default:
                cout << "Invalid choice!" << endl;
                continue; 
        }

        simulate(referenceString, numFrames, strat);
    }

    return 0; 
}