#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

// Structure representing a single process as per report specifications
struct Process {
    string id;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int priority;
    int isEmergency; // 1 = Yes, 0 = No
    
    int completionTime = 0;
    int turnaroundTime = 0;
    int waitingTime = 0;
    bool isCompleted = false;
};

// Structure to hold execution segments for the Gantt Chart
struct GanttSegment {
    string processId;
    int startTime;
    int endTime;
};

int main() {
    int numProcesses;
    int timeQuantum;

    cout << "=== Emergency-Aware CPU Scheduler Simulator ===\n\n";
    cout << "Enter the number of processes: ";
    if (!(cin >> numProcesses) || numProcesses <= 0) {
        cout << "Invalid number of processes.\n";
        return 1;
    }

    cout << "Enter Time Quantum for Normal (Round Robin) processes: ";
    cin >> timeQuantum;

    vector<Process> processes(numProcesses);

    // Input Module
    for (int i = 0; i < numProcesses; i++) {
        cout << "\n--- Process " << i + 1 << " Data ---\n";
        cout << "Process ID (e.g., P1): ";
        cin >> processes[i].id;
        cout << "Arrival Time: ";
        cin >> processes[i].arrivalTime;
        cout << "Burst Time: ";
        cin >> processes[i].burstTime;
        processes[i].remainingTime = processes[i].burstTime;
        cout << "Priority (Lower number = Higher priority): ";
        cin >> processes[i].priority;
        cout << "Emergency Flag (1 = Emergency, 0 = Normal): ";
        cin >> processes[i].isEmergency;
    }

    int currentTime = 0;
    int completedCount = 0;
    string lastRunningProcess = "";
    vector<GanttSegment> ganttChart;
    
    // Tracking Round Robin queue state for Normal processes
    // Keeps track of the last time a normal process was handled to ensure fairness
    int rrIndex = -1; 
    int currentQuantumLeft = timeQuantum;

    cout << "\nStarting Simulation Engine...\n";

    // Execution Engine Loop
    while (completedCount < numProcesses) {
        int selectedIndex = -1;
        bool emergencyArrived = false;

        // 1. Check for available Emergency processes first (Preemptive Priority)
        int highestPriority = 1e9; // Sentinel high value
        for (int i = 0; i < numProcesses; i++) {
            if (!processes[i].isCompleted && processes[i].arrivalTime <= currentTime && processes[i].isEmergency == 1) {
                if (processes[i].priority < highestPriority) {
                    highestPriority = processes[i].priority;
                    selectedIndex = i;
                    emergencyArrived = true;
                }
            }
        }

        // 2. If no emergency exists, apply Round Robin scheduling to arrived Normal processes
        if (!emergencyArrived) {
            // Build a list of currently available normal processes
            vector<int> availableNormal;
            for (int i = 0; i < numProcesses; i++) {
                if (!processes[i].isCompleted && processes[i].arrivalTime <= currentTime && processes[i].isEmergency == 0) {
                    availableNormal.push_back(i);
                }
            }

            if (!availableNormal.empty()) {
                // If a normal process was running and still has quantum left, keep running it
                if (rrIndex != -1 && !processes[rrIndex].isCompleted && processes[rrIndex].isEmergency == 0 && currentQuantumLeft > 0 && processes[rrIndex].arrivalTime <= currentTime) {
                    selectedIndex = rrIndex;
                } else {
                    // Otherwise, pick the next process in a cyclic fashion
                    int nextIdx = 0;
                    if (rrIndex != -1) {
                        auto it = find(availableNormal.begin(), availableNormal.end(), rrIndex);
                        if (it != availableNormal.end()) {
                            nextIdx = (distance(availableNormal.begin(), it) + 1) % availableNormal.size();
                        }
                    }
                    selectedIndex = availableNormal[nextIdx];
                    rrIndex = selectedIndex;
                    currentQuantumLeft = timeQuantum; // Reset quantum clock
                }
            }
        }

        // 3. Handle Idle CPU cycles if no process has arrived yet
        if (selectedIndex == -1) {
            if (!ganttChart.empty() && ganttChart.back().processId == "IDLE") {
                ganttChart.back().endTime++;
            } else {
                ganttChart.push_back({"IDLE", currentTime, currentTime + 1});
            }
            currentTime++;
            rrIndex = -1; // Reset tracking during idle periods
            continue;
        }

        // 4. Execute the selected process for 1 time unit
        processes[selectedIndex].remainingTime--;
        
        // Record execution block to Gantt chart
        if (!ganttChart.empty() && ganttChart.back().processId == processes[selectedIndex].id) {
            ganttChart.back().endTime++;
        } else {
            ganttChart.push_back({processes[selectedIndex].id, currentTime, currentTime + 1});
        }

        if (processes[selectedIndex].isEmergency == 0) {
            currentQuantumLeft--;
        }

        currentTime++;

        // 5. Update process state if it finishes execution
        if (processes[selectedIndex].remainingTime == 0) {
            processes[selectedIndex].isCompleted = true;
            completedCount++;
            processes[selectedIndex].completionTime = currentTime;
            
            // Metrics calculation formulas specified in report
            processes[selectedIndex].turnaroundTime = processes[selectedIndex].completionTime - processes[selectedIndex].arrivalTime;
            processes[selectedIndex].waitingTime = processes[selectedIndex].turnaroundTime - processes[selectedIndex].burstTime;
            
            currentQuantumLeft = timeQuantum; // Reset quantum since process finished
        }
    }

    // --- Performance Evaluation Module ---
    cout << "\n=================================================================================\n";
    cout << "ID\tArrival\tBurst\tPriority\tEmergency\tCompletion\tTurnaround\tWaiting\n";
    cout << "=================================================================================\n";
    
    double totalWT = 0, totalTAT = 0;
    for (const auto& p : processes) {
        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
        cout << p.id << "\t" 
             << p.arrivalTime << "\t" 
             << p.burstTime << "\t" 
             << p.priority << "\t\t" 
             << (p.isEmergency ? "Yes" : "No") << "\t\t" 
             << p.completionTime << "\t\t" 
             << p.turnaroundTime << "\t\t" 
             << p.waitingTime << "\n";
    }
    cout << "=================================================================================\n";
    cout << fixed << setprecision(2);
    cout << "Average Waiting Time: " << totalWT / numProcesses << " units\n";
    cout << "Average Turnaround Time: " << totalTAT / numProcesses << " units\n";

    // --- Visualizing Gantt Chart ---
    cout << "\n=== Gantt Chart Execution Timeline ===\n\n ";
    for (const auto& seg : ganttChart) {
        cout << "|  " << seg.processId << "  ";
    }
    cout << "|\n";

    cout << segs[0].startTime;
    for (const auto& seg : ganttChart) {
        cout << "-------" << seg.endTime;
    }
    cout << "\n\nSimulation Completed Successfully.\n";

    return 0;
}