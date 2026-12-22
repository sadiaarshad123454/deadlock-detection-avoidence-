#ifndef BANKER_H
#define BANKER_H
#include <string>
#include <vector>

typedef std::vector<int> Vec;
typedef std::vector<Vec> Matrix;

// Holds the system state used by the Banker's algorithm
class Banker {
public:
    int n = 0, m = 0;          // n processes, m resource types
    Vec available;
    Matrix maxM, alloc, need;  // need = max - alloc

    bool load(const std::string &file);          // read state from file
    void print() const;
    bool isSafe(Vec &sequence) const;            // safety algorithm
    bool request(int p, const Vec &req);         // resource-request algorithm
    Vec  detectDeadlock() const;                 // returns stuck processes
};

#endif
