#!/bin/bash

echo "Testing PrimeMatch Network Implementation"
echo "========================================="

echo ""
echo "Starting server in background..."
./build/bin/prime_match_demo --party server --networked --port 8080 &
SERVER_PID=$!

# Give server time to start
sleep 2

echo ""
echo "Starting Party 0 (value=10)..."
./build/bin/prime_match_demo --party 0 --value 10 --networked --ip 127.0.0.1 --port 8080 &
PARTY0_PID=$!

echo ""
echo "Starting Party 1 (value=20)..."
./build/bin/prime_match_demo --party 1 --value 20 --networked --ip 127.0.0.1 --port 8080 &
PARTY1_PID=$!

# Wait for all processes to complete
wait $PARTY0_PID
wait $PARTY1_PID
wait $SERVER_PID

echo ""
echo "Network test completed!"