# Deadlock Detection and Avoidance

Operating Systems semester project (C++, Ubuntu Linux, g++ and make).
**Members:** Name 1 (Roll #), Name 2 (Roll #), Name 3 (Roll #)

A small command line tool that shows three deadlock ideas:

| Feature | What it does |
| --- | --- |
| **Banker's algorithm** (avoidance) | Checks if a system state is *safe* and decides if a resource request can be granted |
| **Deadlock detection** | Finds which processes are stuck forever |
| **Resource Allocation Graph** | Draws the wait/hold edges and finds a cycle (cycle = deadlock) |

## Build and run
```
make            # build
make test       # run 11 tests (needs g++ and make)
make demo       # run all samples
```

## Usage
```
./deadlock safe    samples/banker_safe.txt
./deadlock request samples/banker_safe.txt 1 1 0 2    # P1 asks for R0=1 R1=0 R2=2
./deadlock detect  samples/detect_deadlock.txt
./deadlock rag     samples/rag_deadlock.txt
```

## Input formats
**Banker / detect file:** `n m`, then Available, then Max matrix, then Allocation matrix.
Need is calculated automatically (Need = Max - Allocation).

**RAG file:** first line `n m` (processes, resources). Then edges:
`P0 R1` = P0 requests R1, `R0 P1` = R0 is assigned to P1. Lines starting with `#` are comments.
(Each resource has one instance, so a cycle means deadlock.)

## Example output
```
Result: SAFE. Safe sequence: P1 -> P3 -> P4 -> P0 -> P2
Result: CYCLE found -> DEADLOCK!   P0 -> R1 -> P1 -> R0 -> P0
```

## Folders
`src/` C++ code (.cpp), `include/` headers, `tests/` test script, `samples/` input files, `docs/` report and slides.
