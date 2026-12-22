// Banker's algorithm (avoidance) + deadlock detection
#include "banker.h"
#include <fstream>
#include <iostream>
using namespace std;

/* File format:
 *   n m
 *   available (m numbers)
 *   max matrix   (n rows)
 *   alloc matrix (n rows)  */
bool Banker::load(const string &file)
{
    ifstream in(file);
    if (!in) { cout << "Error: cannot open '" << file << "'\n"; return false; }
    if (!(in >> n >> m) || n < 1 || m < 1 || n > 20 || m > 20) {
        cout << "Error: bad process/resource count\n"; return false;
    }
    available.assign(m, 0);
    maxM.assign(n, Vec(m, 0));
    alloc.assign(n, Vec(m, 0));
    need.assign(n, Vec(m, 0));

    for (int j = 0; j < m; j++) in >> available[j];
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) in >> maxM[i][j];
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) in >> alloc[i][j];
    if (!in) { cout << "Error: file has missing numbers\n"; return false; }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            need[i][j] = maxM[i][j] - alloc[i][j];
            if (need[i][j] < 0) {
                cout << "Error: P" << i << " holds more of R" << j << " than its max\n";
                return false;
            }
        }
    return true;
}

void Banker::print() const
{
    cout << "\nProcess |   Max   |  Alloc  |  Need\n";
    cout << "--------+---------+---------+--------\n";
    for (int i = 0; i < n; i++) {
        cout << "  P" << i << "    |";
        for (int j = 0; j < m; j++) cout << " " << maxM[i][j];
        cout << "   |";
        for (int j = 0; j < m; j++) cout << " " << alloc[i][j];
        cout << "   |";
        for (int j = 0; j < m; j++) cout << " " << need[i][j];
        cout << "\n";
    }
    cout << "Available:";
    for (int j = 0; j < m; j++) cout << " " << available[j];
    cout << "\n";
}

// Safety algorithm: can every process finish in some order?
bool Banker::isSafe(Vec &sequence) const
{
    Vec work = available;
    vector<bool> finish(n, false);
    sequence.clear();

    while ((int)sequence.size() < n) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;
            bool ok = true;
            for (int j = 0; j < m; j++)
                if (need[i][j] > work[j]) { ok = false; break; }
            if (ok) {                          // P(i) finishes, gives resources back
                for (int j = 0; j < m; j++) work[j] += alloc[i][j];
                finish[i] = true;
                sequence.push_back(i);
                found = true;
            }
        }
        if (!found) return false;              // nobody can finish -> unsafe
    }
    return true;
}

// Resource-request algorithm: grant only if the new state stays safe
bool Banker::request(int p, const Vec &req)
{
    for (int j = 0; j < m; j++)
        if (req[j] > need[p][j]) {
            cout << "DENIED: P" << p << " asks for more than its declared maximum.\n";
            return false;
        }
    for (int j = 0; j < m; j++)
        if (req[j] > available[j]) {
            cout << "DENIED: not enough resources available, P" << p << " must wait.\n";
            return false;
        }

    Banker t = *this;                          // pretend to allocate
    for (int j = 0; j < m; j++) {
        t.available[j] -= req[j];
        t.alloc[p][j]  += req[j];
        t.need[p][j]   -= req[j];
    }
    Vec seq;
    if (!t.isSafe(seq)) {
        cout << "DENIED: granting would make the system UNSAFE.\n";
        return false;
    }
    *this = t;                                 // safe, make it real
    cout << "GRANTED. Safe sequence after granting:";
    for (int x : seq) cout << " P" << x;
    cout << "\n";
    return true;
}

// Detection: like the safety check, but Need = current request, and
// processes holding nothing count as finished. Leftovers are deadlocked.
Vec Banker::detectDeadlock() const
{
    Vec work = available;
    vector<bool> finish(n);
    for (int i = 0; i < n; i++) {
        bool holds = false;
        for (int j = 0; j < m; j++) if (alloc[i][j] > 0) holds = true;
        finish[i] = !holds;
    }
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;
            bool ok = true;
            for (int j = 0; j < m; j++)
                if (need[i][j] > work[j]) { ok = false; break; }
            if (ok) {
                for (int j = 0; j < m; j++) work[j] += alloc[i][j];
                finish[i] = true;
                changed = true;
            }
        }
    }
    Vec dead;
    for (int i = 0; i < n; i++) if (!finish[i]) dead.push_back(i);
    return dead;
}
