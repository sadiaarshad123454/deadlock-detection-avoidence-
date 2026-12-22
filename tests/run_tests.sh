#!/bin/bash
# Simple test runner: checks that the program prints the expected phrase.
pass=0; fail=0
check() {  # name, expected phrase, command...
    name="$1"; expect="$2"; shift 2
    if "$@" 2>&1 | grep -q "$expect"; then echo "PASS  $name"; pass=$((pass+1))
    else echo "FAIL  $name"; fail=$((fail+1)); fi
}
check "Safe state is safe"            "Result: SAFE"           ./deadlock safe samples/banker_safe.txt
check "Safe sequence is correct"      "P1 -> P3 -> P4 -> P0 -> P2" ./deadlock safe samples/banker_safe.txt
check "Unsafe state is unsafe"        "UNSAFE"                 ./deadlock safe samples/banker_unsafe.txt
check "Safe request granted"          "GRANTED"                ./deadlock request samples/banker_safe.txt 1 1 0 2
check "Request over need denied"      "more than its declared" ./deadlock request samples/banker_safe.txt 1 5 0 0
check "Request > available denied"    "not enough resources"   ./deadlock request samples/banker_safe.txt 0 4 0 0
check "Unsafe-making request denied"  "UNSAFE"                 ./deadlock request samples/banker_safe.txt 4 3 3 0
check "Deadlock detected"             "P0 P1"                  ./deadlock detect samples/detect_deadlock.txt
check "No deadlock when safe"         "NO deadlock"            ./deadlock detect samples/banker_safe.txt
check "RAG cycle found"               "DEADLOCK"               ./deadlock rag samples/rag_deadlock.txt
check "RAG no cycle"                  "NO deadlock"            ./deadlock rag samples/rag_ok.txt
echo "Passed: $pass  Failed: $fail"
[ $fail -eq 0 ]
