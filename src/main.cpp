// Deadlock Detection and Avoidance - simple command line tool
#include "banker.h"
#include "rag.h"
#include <cstdlib>
#include <iostream>
using namespace std;

static void usage()
{
    cout << "Usage:\n"
            "  ./deadlock safe    <file>                  Is the state safe? (Banker's)\n"
            "  ./deadlock request <file> <P> <r0 r1 ...>  Can P get these resources?\n"
            "  ./deadlock detect  <file>                  Find deadlocked processes\n"
            "  ./deadlock rag     <file>                  Resource allocation graph check\n"
            "  ./deadlock demo                            Run all samples\n";
}

static int cmdSafe(const string &file)
{
    Banker b;
    if (!b.load(file)) return 1;
    b.print();
    Vec seq;
    if (b.isSafe(seq)) {
        cout << "\nResult: SAFE. Safe sequence:";
        for (size_t i = 0; i < seq.size(); i++)
            cout << " P" << seq[i] << (i + 1 < seq.size() ? " ->" : "");
        cout << "\n";
    } else cout << "\nResult: UNSAFE (deadlock is possible).\n";
    return 0;
}

static int cmdRequest(int argc, char **argv)
{
    Banker b;
    if (!b.load(argv[2])) return 1;
    int p = atoi(argv[3]);
    if (p < 0 || p >= b.n)      { cout << "Error: bad process number\n"; return 1; }
    if (argc - 4 != b.m)        { cout << "Error: give exactly " << b.m << " numbers\n"; return 1; }
    Vec req;
    for (int j = 0; j < b.m; j++) req.push_back(atoi(argv[4 + j]));
    b.print();
    cout << "\nP" << p << " requests:";
    for (int x : req) cout << " " << x;
    cout << "\n";
    b.request(p, req);
    return 0;
}

static int cmdDetect(const string &file)
{
    Banker b;
    if (!b.load(file)) return 1;
    b.print();
    Vec dead = b.detectDeadlock();
    if (dead.empty()) cout << "\nResult: NO deadlock.\n";
    else {
        cout << "\nResult: DEADLOCK! Stuck processes:";
        for (int x : dead) cout << " P" << x;
        cout << "\n";
    }
    return 0;
}

static int cmdRag(const string &file)
{
    RAG g;
    if (!g.load(file)) return 1;
    g.print();
    vector<int> cycle = g.findCycle();
    if (cycle.empty()) cout << "\nResult: No cycle -> NO deadlock.\n";
    else {
        cout << "\nResult: CYCLE found -> DEADLOCK!\n  ";
        for (int x : cycle) cout << g.name(x) << " -> ";
        cout << g.name(cycle[0]) << "\n";
    }
    return 0;
}

static void demo()
{
    cout << "===== 1. Banker's: safe state =====\n";    cmdSafe("samples/banker_safe.txt");
    cout << "\n===== 2. Banker's: unsafe state =====\n"; cmdSafe("samples/banker_unsafe.txt");
    cout << "\n===== 3. Detection: deadlock =====\n";    cmdDetect("samples/detect_deadlock.txt");
    cout << "\n===== 4. RAG with cycle =====\n";         cmdRag("samples/rag_deadlock.txt");
    cout << "\n===== 5. RAG without cycle =====\n";      cmdRag("samples/rag_ok.txt");
}

int main(int argc, char **argv)
{
    if (argc < 2) { usage(); return 1; }
    string c = argv[1];
    if (c == "demo")                    { demo(); return 0; }
    if (c == "safe"    && argc == 3)    return cmdSafe(argv[2]);
    if (c == "detect"  && argc == 3)    return cmdDetect(argv[2]);
    if (c == "rag"     && argc == 3)    return cmdRag(argv[2]);
    if (c == "request" && argc >= 5)    return cmdRequest(argc, argv);
    usage();
    return 1;
}
