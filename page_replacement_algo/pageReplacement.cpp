#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <iomanip>
#include <climits>

using namespace std;

// ─────────────────────────────────────────────
//  Data Structures
// ─────────────────────────────────────────────

struct Tab {
    int  id;
    string url;
    string title;
};

struct PageFaultEvent {
    int  time;
    int  tabId;
    string url;
    string algo;
    int  frameEvicted;   // -1 if no eviction (empty frame used)
};

struct SimResult {
    int  totalAccesses;
    int  pageFaults;
    int  pageHits;
    double faultRate;
    vector<PageFaultEvent> log;
    // snapshot of frames at each step: frames[t] = list of tab ids in RAM
    vector<vector<int>> frameSnapshots;
    vector<int>         accessSequence;
};

// ─────────────────────────────────────────────
//  Helper – display frames
// ─────────────────────────────────────────────
void printFrames(const vector<int>& frames, int capacity) {
    cout << "  RAM Frames: ";
    for (int i = 0; i < capacity; i++) {
        if (i < (int)frames.size() && frames[i] != -1)
            cout << "T" << frames[i] << " ";
        else
            cout << "-- ";
    }
    cout << "\n";
}

// ─────────────────────────────────────────────
//  FIFO Page Replacement
// ─────────────────────────────────────────────
SimResult simulateFIFO(const vector<int>& accessSeq,
                       const vector<Tab>& tabs, int capacity)
{
    SimResult res;
    res.totalAccesses = accessSeq.size();
    res.pageFaults    = 0;
    res.pageHits      = 0;
    res.accessSequence = accessSeq;

    vector<int> frames;          // current pages in RAM
    queue<int>  fifoQueue;       // order of arrival
    unordered_map<int,bool> inRAM;

    for (int t = 0; t < (int)accessSeq.size(); t++) {
        int tabId = accessSeq[t];

        if (inRAM.count(tabId) && inRAM[tabId]) {
            // HIT
            res.pageHits++;
        } else {
            // FAULT
            res.pageFaults++;
            PageFaultEvent ev;
            ev.time      = t;
            ev.tabId     = tabId;
            ev.url       = tabs[tabId].url;
            ev.algo      = "FIFO";
            ev.frameEvicted = -1;

            if ((int)frames.size() < capacity) {
                frames.push_back(tabId);
                fifoQueue.push(tabId);
            } else {
                int evict = fifoQueue.front(); fifoQueue.pop();
                ev.frameEvicted = evict;
                inRAM[evict] = false;
                auto it = find(frames.begin(), frames.end(), evict);
                if (it != frames.end()) *it = tabId;
                fifoQueue.push(tabId);
            }
            inRAM[tabId] = true;
            res.log.push_back(ev);
        }
        res.frameSnapshots.push_back(frames);
    }

    res.faultRate = 100.0 * res.pageFaults / res.totalAccesses;
    return res;
}

// ─────────────────────────────────────────────
//  LRU Page Replacement
// ─────────────────────────────────────────────
SimResult simulateLRU(const vector<int>& accessSeq,
                      const vector<Tab>& tabs, int capacity)
{
    SimResult res;
    res.totalAccesses  = accessSeq.size();
    res.pageFaults     = 0;
    res.pageHits       = 0;
    res.accessSequence = accessSeq;

    vector<int> frames;
    unordered_map<int,int> lastUsed;   // tabId -> last access time

    for (int t = 0; t < (int)accessSeq.size(); t++) {
        int tabId = accessSeq[t];
        auto it = find(frames.begin(), frames.end(), tabId);

        if (it != frames.end()) {
            res.pageHits++;
        } else {
            res.pageFaults++;
            PageFaultEvent ev;
            ev.time      = t;
            ev.tabId     = tabId;
            ev.url       = tabs[tabId].url;
            ev.algo      = "LRU";
            ev.frameEvicted = -1;

            if ((int)frames.size() < capacity) {
                frames.push_back(tabId);
            } else {
                // find LRU victim
                int lruTime = INT_MAX, lruIdx = 0;
                for (int i = 0; i < (int)frames.size(); i++) {
                    if (lastUsed[frames[i]] < lruTime) {
                        lruTime = lastUsed[frames[i]];
                        lruIdx  = i;
                    }
                }
                ev.frameEvicted = frames[lruIdx];
                frames[lruIdx]  = tabId;
            }
            res.log.push_back(ev);
        }
        lastUsed[tabId] = t;
        res.frameSnapshots.push_back(frames);
    }

    res.faultRate = 100.0 * res.pageFaults / res.totalAccesses;
    return res;
}

// ─────────────────────────────────────────────
//  Optimal Page Replacement
// ─────────────────────────────────────────────
SimResult simulateOptimal(const vector<int>& accessSeq,
                          const vector<Tab>& tabs, int capacity)
{
    SimResult res;
    res.totalAccesses  = accessSeq.size();
    res.pageFaults     = 0;
    res.pageHits       = 0;
    res.accessSequence = accessSeq;

    vector<int> frames;

    for (int t = 0; t < (int)accessSeq.size(); t++) {
        int tabId = accessSeq[t];
        auto it = find(frames.begin(), frames.end(), tabId);

        if (it != frames.end()) {
            res.pageHits++;
        } else {
            res.pageFaults++;
            PageFaultEvent ev;
            ev.time      = t;
            ev.tabId     = tabId;
            ev.url       = tabs[tabId].url;
            ev.algo      = "Optimal";
            ev.frameEvicted = -1;

            if ((int)frames.size() < capacity) {
                frames.push_back(tabId);
            } else {
                // find the page used farthest in future
                int farthestIdx  = 0;
                int farthestTime = -1;
                for (int i = 0; i < (int)frames.size(); i++) {
                    int nextUse = INT_MAX;
                    for (int j = t + 1; j < (int)accessSeq.size(); j++) {
                        if (accessSeq[j] == frames[i]) { nextUse = j; break; }
                    }
                    if (nextUse > farthestTime) {
                        farthestTime = nextUse;
                        farthestIdx  = i;
                    }
                }
                ev.frameEvicted    = frames[farthestIdx];
                frames[farthestIdx] = tabId;
            }
            res.log.push_back(ev);
        }
        res.frameSnapshots.push_back(frames);
    }

    res.faultRate = 100.0 * res.pageFaults / res.totalAccesses;
    return res;
}

// ─────────────────────────────────────────────
//  Print detailed simulation report
// ─────────────────────────────────────────────
void printReport(const SimResult& res, const vector<Tab>& tabs,
                 int capacity, const string& algoName)
{
    cout << "\n";
    cout << "╔══════════════════════════════════════════════════════════════╗\n";
    cout << "║  Algorithm: " << left << setw(49) << algoName << "║\n";
    cout << "╚══════════════════════════════════════════════════════════════╝\n";

    cout << "\n── Step-by-step execution ──\n\n";

    for (int t = 0; t < (int)res.accessSequence.size(); t++) {
        int tabId = res.accessSequence[t];

        // did a fault happen at this step?
        bool isFault = false;
        int  evicted = -1;
        for (auto& ev : res.log) {
            if (ev.time == t) { isFault = true; evicted = ev.frameEvicted; break; }
        }

        cout << "Step " << setw(3) << t + 1
             << "  |  Click: T" << tabId
             << " (" << tabs[tabId].title << ")"
             << "  |  " << (isFault ? "PAGE FAULT" : "HIT       ");

        if (isFault && evicted != -1)
            cout << "  |  Evicted: T" << evicted
                 << " (" << tabs[evicted].title << ")";
        else if (isFault)
            cout << "  |  Loaded into empty frame";

        cout << "\n";
        printFrames(res.frameSnapshots[t], capacity);
    }

    cout << "\n── Fault event log ──\n\n";
    if (res.log.empty()) {
        cout << "  No page faults recorded.\n";
    } else {
        cout << left
             << setw(6)  << "Step"
             << setw(6)  << "Tab"
             << setw(35) << "URL"
             << setw(12) << "Evicted"
             << "\n";
        cout << string(59, '-') << "\n";
        for (auto& ev : res.log) {
            cout << setw(6)  << ev.time + 1
                 << setw(6)  << ("T" + to_string(ev.tabId))
                 << setw(35) << ev.url
                 << setw(12) << (ev.frameEvicted == -1 ? "--" : "T" + to_string(ev.frameEvicted))
                 << "\n";
        }
    }

    cout << "\n── Summary ──\n\n";
    cout << "  Total Tab Accesses : " << res.totalAccesses << "\n";
    cout << "  Page Hits          : " << res.pageHits      << "\n";
    cout << "  Page Faults        : " << res.pageFaults    << "\n";
    cout << fixed << setprecision(2);
    cout << "  Fault Rate         : " << res.faultRate     << "%\n";
    cout << "  Hit  Rate          : " << 100.0 - res.faultRate << "%\n";
}

// ─────────────────────────────────────────────
//  Comparison summary across all algorithms
// ─────────────────────────────────────────────
void printComparison(const SimResult& fifo,
                     const SimResult& lru,
                     const SimResult& opt)
{
    cout << "\n";
    cout << "╔══════════════════════════════════════════════════════════════╗\n";
    cout << "║              ALGORITHM COMPARISON SUMMARY                   ║\n";
    cout << "╚══════════════════════════════════════════════════════════════╝\n\n";

    cout << left
         << setw(12) << "Algorithm"
         << setw(10) << "Faults"
         << setw(10) << "Hits"
         << setw(12) << "Fault Rate"
         << setw(12) << "Hit Rate"
         << "\n";
    cout << string(56, '-') << "\n";

    auto printRow = [](const string& name, const SimResult& r) {
        cout << fixed << setprecision(2)
             << left
             << setw(12) << name
             << setw(10) << r.pageFaults
             << setw(10) << r.pageHits
             << setw(12) << (to_string((int)r.faultRate) + ".00%")
             << setw(12) << (to_string((int)(100.0 - r.faultRate)) + ".00%")
             << "\n";
    };

    printRow("FIFO",    fifo);
    printRow("LRU",     lru);
    printRow("Optimal", opt);

    cout << "\n  Best algorithm (fewest faults): ";
    if (opt.pageFaults <= lru.pageFaults && opt.pageFaults <= fifo.pageFaults)
        cout << "Optimal (theoretical lower bound)\n";
    else if (lru.pageFaults <= fifo.pageFaults)
        cout << "LRU\n";
    else
        cout << "FIFO\n";

    cout << "\n  Note: Optimal is non-implementable in real systems (requires\n";
    cout << "        future knowledge). It serves as the performance ceiling.\n";
}

// ─────────────────────────────────────────────
//  Main
// ─────────────────────────────────────────────
int main()
{
    cout << "╔══════════════════════════════════════════════════════════════╗\n";
    cout << "║     GOOGLE CHROME TAB MANAGER — Page Replacement Simulator  ║\n";
    cout << "╚══════════════════════════════════════════════════════════════╝\n\n";
    cout << "  Real-world scenario:\n";
    cout << "  You have many browser tabs open. Your laptop's RAM can only\n";
    cout << "  hold a limited number of tab pages at once. When you switch\n";
    cout << "  to a tab not in RAM, Chrome must reload it — this is a PAGE\n";
    cout << "  FAULT. This simulator compares FIFO, LRU, and Optimal.\n\n";

    // ── Step 1: define tabs ──
    int numTabs;
    cout << "Enter number of open browser tabs (e.g. 6): ";
    cin  >> numTabs;
    if (numTabs <= 0) { cout << "Invalid.\n"; return 1; }

    vector<Tab> tabs(numTabs);
    cout << "\nEnter tab details (id starts from 0):\n";
    for (int i = 0; i < numTabs; i++) {
        tabs[i].id = i;
        cout << "  Tab T" << i << " — URL   : ";
        cin  >> tabs[i].url;
        cout << "  Tab T" << i << " — Title : ";
        cin  >> tabs[i].title;
    }

    // ── Step 2: RAM capacity ──
    int capacity;
    cout << "\nHow many tabs can RAM hold at once? (e.g. 3): ";
    cin  >> capacity;
    if (capacity <= 0 || capacity > numTabs) {
        cout << "Invalid capacity.\n"; return 1;
    }

    // ── Step 3: access sequence ──
    int seqLen;
    cout << "\nEnter number of tab-click events (access sequence length): ";
    cin  >> seqLen;
    if (seqLen <= 0) { cout << "Invalid.\n"; return 1; }

    vector<int> accessSeq(seqLen);
    cout << "Enter tab IDs clicked in order (0 to " << numTabs - 1 << "):\n";
    for (int i = 0; i < seqLen; i++) {
        cout << "  Click " << i + 1 << ": T";
        cin  >> accessSeq[i];
        if (accessSeq[i] < 0 || accessSeq[i] >= numTabs) {
            cout << "Invalid tab ID.\n"; return 1;
        }
    }

    // ── Step 4: run all three algorithms ──
    cout << "\n\nRunning simulations...\n";
    SimResult fifoRes = simulateFIFO   (accessSeq, tabs, capacity);
    SimResult lruRes  = simulateLRU    (accessSeq, tabs, capacity);
    SimResult optRes  = simulateOptimal(accessSeq, tabs, capacity);

    // ── Step 5: print reports ──
    printReport(fifoRes, tabs, capacity, "FIFO (First-In First-Out)");
    printReport(lruRes,  tabs, capacity, "LRU  (Least Recently Used)");
    printReport(optRes,  tabs, capacity, "Optimal (Belady's Algorithm)");
    printComparison(fifoRes, lruRes, optRes);

    cout << "\nSimulation complete.\n";
    return 0;
}