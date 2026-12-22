# The ideas in plain words

**Deadlock** = processes waiting for each other forever (P0 holds a pen and wants paper, P1 holds paper and wants a pen).

**Banker's algorithm (avoidance)** works like a careful bank. Before lending, it asks:
"If I give this, can everyone still finish in *some* order?" If yes (safe state) it lends, otherwise the process waits.
- Need = Max - Allocation
- Safety check: find a process whose Need <= Available, let it finish, take back its resources, repeat.

**Detection** lets deadlock happen, then looks for processes that can never finish.

**Resource Allocation Graph:** circles = processes, squares = resources.
Arrow P -> R means "P wants R". Arrow R -> P means "R is held by P". A cycle means deadlock (for single-instance resources).
