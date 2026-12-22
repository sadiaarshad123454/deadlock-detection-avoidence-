// Resource Allocation Graph: a cycle means deadlock (single-instance resources)
#include "rag.h"
#include <fstream>
#include <iostream>
#include <sstream>
using namespace std;

/* File format:
 *   n m          (processes, resources)
 *   P0 R1        request edge: P0 wants R1
 *   R0 P1        assignment edge: R0 is held by P1
 * Lines starting with # are comments. */
bool RAG::load(const string &file)
{
    ifstream in(file);
    if (!in) { cout << "Error: cannot open '" << file << "'\n"; return false; }

    string line;
    bool gotHeader = false;
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream ss(line);
        if (!gotHeader) {
            if (!(ss >> n >> m) || n < 1 || m < 1 || n + m > 40) {
                cout << "Error: bad header\n"; return false;
            }
            adj.assign(n + m, vector<int>());
            gotHeader = true;
            continue;
        }
        char a, b; int x, y;
        if (!(ss >> a >> x >> b >> y)) continue;
        if (a == 'P' && b == 'R' && x < n && y < m)
            adj[x].push_back(n + y);               // request edge  P -> R
        else if (a == 'R' && b == 'P' && x < m && y < n)
            adj[n + x].push_back(y);               // assignment    R -> P
        else
            cout << "Warning: skipped bad edge: " << line << "\n";
    }
    if (!gotHeader) { cout << "Error: empty file\n"; return false; }
    return true;
}

string RAG::name(int id) const
{
    return id < n ? "P" + to_string(id) : "R" + to_string(id - n);
}

void RAG::print() const
{
    cout << "\nEdges in the graph:\n";
    for (int u = 0; u < n + m; u++)
        for (int v : adj[u])
            cout << "  " << name(u) << " -> " << name(v)
                 << (u < n ? "   (request)\n" : "   (assigned)\n");
}

// DFS colours: 0 = new, 1 = on current path, 2 = done
bool RAG::dfs(int u, vector<int> &color, vector<int> &parent,
              vector<int> &cycle) const
{
    color[u] = 1;
    for (int v : adj[u]) {
        if (color[v] == 0) {
            parent[v] = u;
            if (dfs(v, color, parent, cycle)) return true;
        } else if (color[v] == 1) {                // back edge -> cycle
            vector<int> tmp;
            for (int x = u; x != v; x = parent[x]) tmp.push_back(x);
            tmp.push_back(v);
            cycle.assign(tmp.rbegin(), tmp.rend());
            return true;
        }
    }
    color[u] = 2;
    return false;
}

vector<int> RAG::findCycle() const
{
    vector<int> color(n + m, 0), parent(n + m, -1), cycle;
    for (int i = 0; i < n + m; i++)
        if (color[i] == 0 && dfs(i, color, parent, cycle)) break;
    return cycle;
}
