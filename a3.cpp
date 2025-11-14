#include <iostream>
#include <vector>
#include <string>
#include <iomanip>      // For std::setw and std::left (for formatting)
#include <algorithm>    // For std::sort
#include <limits>       // For std::numeric_limits
#include <thread>       // For std::this_thread::sleep_for
#include <chrono>       // For std::chrono::milliseconds

// Using namespace std to keep it simple, like Java's imports
using namespace std;

/**
 * 1. Process Struct
 * This is the C++ equivalent of your Java 'Process' class.
 * A 'struct' is just a 'class' where members are public by default.
 */
struct Process {
    // Fields
    int pid;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int startTime;
    int completionTime;
    int waitingTime;
    int turnaroundTime;
    int allocatedBlock;
    bool isCompleted;
    bool isAllocated;
    int memoryRequired;

    // Constructor (like your Java constructor)
    Process(int p, int at, int bt, int mem) {
        pid = p;
        arrivalTime = at;
        burstTime = bt;
        remainingTime = bt;
        memoryRequired = mem;
        
        // Initialize defaults
        startTime = -1;
        completionTime = 0;
        waitingTime = 0;
        turnaroundTime = 0;
        allocatedBlock = -1;
        isCompleted = false;
        isAllocated = false;
    }
};

/**
 * 2. Strategy Enum
 * enum class is the standard C++11 way to create a typed enum.
 */
enum class Strategy {
    FIRST_FIT,
    NEXT_FIT,
    WORST_FIT,
    BEST_FIT
};

// Helper function to convert enum to a printable string
string strategy_to_string(Strategy strat) {
    switch (strat) {
        case Strategy::FIRST_FIT: return "FIRST FIT";
        case Strategy::NEXT_FIT:  return "NEXT FIT";
        case Strategy::WORST_FIT: return "WORST FIT";
        case Strategy::BEST_FIT:  return "BEST FIT";
    }
    return "UNKNOWN";
}

/**
 * 3. Reset Processes
 * Helper function to reset all processes before a new simulation.
 * We pass the vector by reference (&) to modify the original.
 */
void reset_processes(vector<Process>& processes) {
    for (Process& p : processes) { // Use &p to modify the actual process
        p.remainingTime = p.burstTime;
        p.startTime = -1;
        p.completionTime = 0;
        p.waitingTime = 0;
        p.turnaroundTime = 0;
        p.allocatedBlock = -1;
        p.isCompleted = false;
        p.isAllocated = false;
    }
}

/**
 * 4. The Simulation Function
 * This is the main logic, translated from your Java 'simulate' method.
 */
void simulate(vector<Process>& processes, const vector<int>& memoryBlocks, Strategy strat) {
    int time = 0, completed = 0;
    
    // C++ vector of bools, all initialized to false
    vector<bool> blockOccupied(memoryBlocks.size(), false); 
    int nextFitPointer = 0;

    cout << "\n--- " << strategy_to_string(strat) << " Simulation ---\n\n";

    while (completed < processes.size()) {

        // --- Allocation Stage ---
        for (Process& p : processes) { // Use &p to modify the process
            if (p.arrivalTime <= time && !p.isAllocated && !p.isCompleted) {
                int chosenBlock = -1;
                
                // We add {} to each case to fix the "crosses initialization" error
                switch (strat) {
                    case Strategy::FIRST_FIT: {
                        for (int i = 0; i < memoryBlocks.size(); i++) {
                            if (!blockOccupied[i] && memoryBlocks[i] >= p.memoryRequired) {
                                chosenBlock = i;
                                break;
                            }
                        }
                        break;
                    } 
                    case Strategy::NEXT_FIT: {
                        int count = 0;
                        int idx = nextFitPointer;
                        while (count < memoryBlocks.size()) {
                            if (!blockOccupied[idx] && memoryBlocks[idx] >= p.memoryRequired) {
                                chosenBlock = idx;
                                break;
                            }
                            idx = (idx + 1) % memoryBlocks.size();
                            count++;
                        }
                        if (chosenBlock != -1) {
                            nextFitPointer = (chosenBlock + 1) % memoryBlocks.size();
                        }
                        break;
                    }
                    case Strategy::WORST_FIT: {
                        int maxSize = -1;
                        for (int i = 0; i < memoryBlocks.size(); i++) {
                            if (!blockOccupied[i] && memoryBlocks[i] >= p.memoryRequired
                                && memoryBlocks[i] > maxSize) {
                                maxSize = memoryBlocks[i];
                                chosenBlock = i;
                            }
                        }
                        break;
                    }
                    case Strategy::BEST_FIT: {
                        // C++ equivalent of Integer.MAX_VALUE
                        int minSize = numeric_limits<int>::max(); 
                        for (int i = 0; i < memoryBlocks.size(); i++) {
                            if (!blockOccupied[i] && memoryBlocks[i] >= p.memoryRequired
                                && memoryBlocks[i] < minSize) {
                                minSize = memoryBlocks[i];
                                chosenBlock = i;
                            }
                        }
                        break;
                    }
                } // End switch

                if (chosenBlock != -1) {
                    blockOccupied[chosenBlock] = true;
                    p.allocatedBlock = chosenBlock;
                    p.isAllocated = true;
                    cout << "Time " << time << ": P" << p.pid
                         << " allocated to Block " << (chosenBlock + 1) << endl;
                } else {
                    cout << "Time " << time << ": P" << p.pid << " waiting for memory." << endl;
                }
            }
        } // End allocation loop

        // --- CPU Execution Stage ---
        bool ran = false;
        for (Process& p : processes) { // Use &p to modify the process
            if (p.isAllocated && !p.isCompleted) {
                if (p.startTime == -1) {
                    p.startTime = time;
                    cout << "Time " << time << ": P" << p.pid << " started." << endl;
                }

                cout << "Time " << time << ": ";
                // Use const& q since we are only reading it
                for (const Process& q : processes) { 
                    if (q.arrivalTime <= time && !q.isCompleted) {
                        if (q.pid == p.pid)
                            cout << "[P" << q.pid << ": RUNNING] ";
                        else if (!q.isAllocated)
                            cout << "[P" << q.pid << ": WAITING for memory] ";
                        else
                            cout << "[P" << q.pid << ": WAITING for CPU] ";
                    }
                }
                cout << endl;

                p.remainingTime--;
                ran = true;
                if (p.remainingTime == 0) {
                    p.isCompleted = true;
                    p.completionTime = time + 1;
                    p.turnaroundTime = p.completionTime - p.arrivalTime;
                    p.waitingTime = p.turnaroundTime - p.burstTime;
                    blockOccupied[p.allocatedBlock] = false; // Release the block
                    cout << "Time " << (time + 1)
                         << ": P" << p.pid << " completed. Block "
                         << (p.allocatedBlock + 1) + " released.\n\n";
                    completed++;
                }
                break; // Only run one process per time unit (FCFS for allocated)
            }
        }
        
        if (!ran && completed < processes.size()) {
            cout << "Time " << time << ": CPU is IDLE." << endl;
        }

        // --- Print Block Status Table ---
        cout << "\nCurrent Memory Block Status:\n";
        // Use <iomanip> for formatting
        cout << left << setw(8) << "BlockNo" << setw(10) << "Status"
             << setw(12) << "Process" << setw(14) << "Block Size"
             << setw(14) << "Memory Left" << endl;

        for (int i = 0; i < memoryBlocks.size(); i++) {
            string status, proc;
            int memLeft;
            
            // C++ equivalent of 'Process owner = null' is a pointer
            Process* owner = nullptr; 
            for (Process& p : processes) {
                if (p.allocatedBlock == i && p.isAllocated && !p.isCompleted) {
                    owner = &p; // Store the *address* of the process
                    break;
                }
            }
            
            if (owner != nullptr) { // Check if the pointer is not null
                status = "OCCUPIED";
                proc = "P" + to_string(owner->pid); // Use -> for pointers
                memLeft = memoryBlocks[i] - owner->memoryRequired;
            } else {
                status = "FREE";
                proc = "-";
                memLeft = memoryBlocks[i];
            }
            cout << left << setw(8) << (i + 1) << setw(10) << status
                 << setw(12) << proc << setw(14) << memoryBlocks[i]
                 << setw(14) << memLeft << endl;
        }
        cout << endl;

        // C++ equivalent of Thread.sleep(500)
        this_thread::sleep_for(chrono::milliseconds(500));
        time++;
    }

    // --- Print Final Summary ---
    cout << "--- Summary ---\n";
    cout << left << setw(6) << "PID" << setw(8) << "Arrival"
         << setw(8) << "Burst" << setw(12) << "MemReq"
         << setw(8) << "Start" << setw(12) << "Turnaround"
         << setw(8) << "Waiting" << endl;
         
    for (const Process& p : processes) { // Use const& for read-only
        cout << left << "P" << setw(5) << p.pid
             << setw(8) << p.arrivalTime
             << setw(8) << p.burstTime
             << setw(12) << p.memoryRequired
             << setw(8) << p.startTime
             << setw(12) << p.turnaroundTime
             << setw(8) << p.waitingTime << endl;
    }
}

/**
 * 5. Main Function
 * The entry point of the program, like Java's main.
 */
int main() {
    cout << "Enter number of memory blocks: ";
    int m;
    cin >> m; 
    vector<int> memoryBlocks(m);
    for (int i = 0; i < m; i++) {
        cout << "Enter size of memory block " << (i + 1) << ": ";
        cin >> memoryBlocks[i];
    }

    cout << "Enter number of processes: ";
    int n;
    cin >> n;
    vector<Process> processes; // Create an empty vector
    for (int i = 0; i < n; i++) {
        cout << "Enter arrival time for Process P" << (i + 1) << ": ";
        int at;
        cin >> at;
        cout << "Enter burst time for Process P" << (i + 1) << ": ";
        int bt;
        cin >> bt;
        cout << "Enter memory required for Process P" << (i + 1) << ": ";
        int mem;
        cin >> mem;
        
        // Add a new Process to the vector
        processes.push_back(Process(i + 1, at, bt, mem));
    }

    
    sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrivalTime < b.arrivalTime;
    });

    while (true) {
        cout << "\nChoose allocation strategy:\n";
        cout << "1. First Fit\n";
        cout << "2. Next Fit\n";
        cout << "3. Worst Fit\n";
        cout << "4. Best Fit\n";
        cout << "5. Exit\n";
        cout << "Enter choice [1-5]: ";
        int choice;
        cin >> choice;

        if (choice == 5) {
            break;
        }

        Strategy strat;
        switch (choice) {
            case 1: strat = Strategy::FIRST_FIT; break;
            case 2: strat = Strategy::NEXT_FIT; break;
            case 3: strat = Strategy::WORST_FIT; break;
            case 4: strat = Strategy::BEST_FIT; break;
            default:
                cout << "Invalid choice, please try again.\n";
                continue;
        }

        // Reset process states before running the simulation
        reset_processes(processes);
        
        // Run the simulation
        simulate(processes, memoryBlocks, strat);
    }

    return 0; // Indicates successful execution
}