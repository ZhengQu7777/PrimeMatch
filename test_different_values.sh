#!/bin/bash

# Function to test a pair of values
test_values() {
    local v0=$1
    local v1=$2
    local expected_b0=""
    local expected_b1=""
    
    if [ $v0 -le $v1 ]; then
        expected_b0="true"
    else
        expected_b0="false"
    fi
    
    if [ $v1 -le $v0 ]; then
        expected_b1="true"
    else
        expected_b1="false"
    fi
    
    echo ""
    echo "Testing v0=$v0, v1=$v1 (expected: b0=$expected_b0, b1=$expected_b1)"
    echo "=================================================================="
    
    # Start server
    ./build/bin/prime_match_demo --party server --networked --port 8080 &
    SERVER_PID=$!
    
    # Give server time to start
    sleep 1
    
    # Start parties
    ./build/bin/prime_match_demo --party 0 --value $v0 --networked --ip 127.0.0.1 --port 8080 &
    PARTY0_PID=$!
    ./build/bin/prime_match_demo --party 1 --value $v1 --networked --ip 127.0.0.1 --port 8080 &
    PARTY1_PID=$!
    
    # Wait for completion
    wait $PARTY0_PID 2>/dev/null
    wait $PARTY1_PID 2>/dev/null
    wait $SERVER_PID 2>/dev/null
    
    sleep 1
}

echo "PrimeMatch Network Protocol Test Suite"
echo "======================================"

# Test case 1: v0 < v1
test_values 10 20

# Test case 2: v0 > v1  
test_values 30 15

# Test case 3: v0 = v1
test_values 25 25

# Test case 4: Edge case - 0 vs large number
test_values 0 100

# Test case 5: Edge case - large vs small
test_values 255 1

echo ""
echo "All network tests completed!"