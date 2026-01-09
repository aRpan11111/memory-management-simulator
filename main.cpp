#include <iostream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <algorithm>

using namespace std;

/* ---------- FIFO PAGE REPLACEMENT ---------- */
int fifoPageFaults(vector<int>& pages, int frames) {
    unordered_set<int> s;
    queue<int> q;
    int faults = 0;

    for (int page : pages) {
        if (s.find(page) == s.end()) {
            faults++;
            if (s.size() == frames) {
                int removed = q.front();
                q.pop();
                s.erase(removed);
            }
            s.insert(page);
            q.push(page);
        }
    }
    return faults;
}

/* ---------- LRU PAGE REPLACEMENT ---------- */
int lruPageFaults(vector<int>& pages, int frames) {
    unordered_set<int> s;
    unordered_map<int, int> lastUsed;
    int faults = 0;

    for (int i = 0; i < pages.size(); i++) {
        int page = pages[i];
        if (s.find(page) == s.end()) {
            faults++;
            if (s.size() == frames) {
                int lruPage = pages[i];
                int minIndex = i;
                for (int p : s) {
                    if (lastUsed[p] < minIndex) {
                        minIndex = lastUsed[p];
                        lruPage = p;
                    }
                }
                s.erase(lruPage);
            }
            s.insert(page);
        }
        lastUsed[page] = i;
    }
    return faults;
}

/* ---------- OPTIMAL PAGE REPLACEMENT ---------- */
int optimalPageFaults(vector<int>& pages, int frames) {
    unordered_set<int> s;
    int faults = 0;

    for (int i = 0; i < pages.size(); i++) {
        int page = pages[i];

        if (s.find(page) == s.end()) {
            faults++;

            if (s.size() == frames) {
                int pageToRemove = -1;
                int farthest = i + 1;

                for (int p : s) {
                    int j;
                    for (j = i + 1; j < pages.size(); j++) {
                        if (pages[j] == p)
                            break;
                    }
                    if (j > farthest) {
                        farthest = j;
                        pageToRemove = p;
                    }
                    if (j == pages.size()) {
                        pageToRemove = p;
                        break;
                    }
                }
                s.erase(pageToRemove);
            }
            s.insert(page);
        }
    }
    return faults;
}

/* ---------- MAIN ---------- */
int main() {
    int n, frames;

    cout << "Enter number of pages: ";
    cin >> n;

    vector<int> pages(n);
    cout << "Enter page reference string:\n";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> frames;

    cout << "\n--- Page Fault Analysis ---\n";
    cout << "FIFO Page Faults   : " << fifoPageFaults(pages, frames) << endl;
    cout << "LRU Page Faults    : " << lruPageFaults(pages, frames) << endl;
    cout << "Optimal Page Faults: " << optimalPageFaults(pages, frames) << endl;

    cout << "\nSimulation Complete.\n";
    return 0;
}
