#ifndef RAG_H
#define RAG_H
#include <string>
#include <vector>

// Resource Allocation Graph (each resource has one instance)
// Nodes: processes 0..n-1, resources n..n+m-1
class RAG {
public:
    int n = 0, m = 0;
    std::vector<std::vector<int>> adj;           // adjacency list

    bool load(const std::string &file);
    void print() const;
    std::vector<int> findCycle() const;          // empty = no cycle
    std::string name(int id) const;              // "P0" or "R1"
private:
    bool dfs(int u, std::vector<int> &color, std::vector<int> &parent,
             std::vector<int> &cycle) const;
};

#endif
