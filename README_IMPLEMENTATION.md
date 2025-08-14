# Prime Match Protocol 4.2 C++ Implementation

This directory contains a C++ implementation of Protocol 4.2 (Semi-honest secure comparison protocol) from the Prime Match paper.

## Project Structure

```
PrimeMatch/
├── src/                           # Source code directory
│   ├── common_types.hpp           # Common type definitions and constants
│   ├── secret_sharing.hpp/.cpp    # Additive secret sharing implementation
│   ├── coin_tossing.hpp/.cpp      # Coin-tossing protocol for shared randomness
│   ├── comparison_algorithms.hpp/.cpp # ComparisonInitial and ComparisonFinal algorithms
│   ├── secure_comparison_protocol.hpp/.cpp # Main Protocol 4.2 implementation
│   ├── main.cpp                   # Demo program with test cases
│   └── party_simulation.cpp       # Two-party protocol simulation
├── build/                         # CMake generated files (build artifacts)
├── CMakeLists.txt                 # CMake build configuration
├── Makefile                       # Legacy Makefile (deprecated)
├── CLAUDE.md                      # Documentation for Claude Code
├── README_IMPLEMENTATION.md       # This file
└── (Usenix 2024) Pirme Match.pdf # Original research paper
```

## Key Components

### 1. ComparisonAlgorithms Class
Implements Algorithm 1 (ComparisonInitial) and Algorithm 2 (ComparisonFinal) from the paper:

```cpp
// Algorithm 1: Linear operations on bit decompositions
InitialResult comparison_initial(const BitVector& v0_bits, const BitVector& v1_bits);

// Algorithm 2: Non-linear final computation
ComparisonResult comparison_final(const FieldVector& d0, const FieldVector& d1);
```

### 2. SecretSharing Class
Provides additive secret sharing over finite fields:

```cpp
// Share a field element between two parties
FieldShare share_field_element(FieldElement value);

// Reconstruct from shares
FieldElement reconstruct_field_element(const FieldShare& shares);
```

### 3. SecureComparisonProtocol Class
Main implementation of Protocol 4.2:

```cpp
// Execute complete protocol
ComparisonResult execute_protocol(int party_id, uint64_t value, uint64_t other_party_value);
```

## Protocol Flow

1. **Coin-tossing**: Generate shared randomness
2. **Bit decomposition**: Convert integers to bit vectors
3. **Secret sharing**: Create additive shares of bits
4. **ComparisonInitial**: Linear comparison operations
5. **Share exchange**: Parties send shares to server
6. **ComparisonFinal**: Server reconstructs and computes result

## Security Properties

- **Semi-honest security**: Protects against honest-but-curious adversaries
- **Field arithmetic**: Operations in prime field Fq
- **Information-theoretic**: No information leakage from intermediate values
- **Randomization**: Uses permutations and random scalars for security

## Building and Running

### Prerequisites
- C++17 compatible compiler (g++, clang++)
- CMake 3.16 or higher

### Build Commands

```bash
# Create build directory and configure
cd build
cmake ..

# Build the project
cmake --build .

# Or build specific targets
cmake --build . --target prime_match_demo
cmake --build . --target party_simulation

# Run the demo
./bin/prime_match_demo

# Run party simulation
./bin/party_simulation

# Clean build files
rm -rf build/*

# Alternative: Use custom targets
cmake --build . --target run_demo
cmake --build . --target run_party_sim
```

### Legacy Build (using Makefile)
The old Makefile is still available but deprecated:
```bash
# Build with legacy Makefile
make

# Run with legacy Makefile
make run
```

### Expected Output

The demo program tests:
1. Secret sharing functionality
2. Comparison algorithms directly
3. Complete secure protocol execution

Example output:
```
Prime Match Protocol 4.2 Implementation
======================================

=== Testing Secret Sharing ===
Field element sharing test:
  Original: 12345
  Reconstructed: 12345
  Test: PASS

=== Testing ComparisonAlgorithms ===
Comparison Result for v0=15, v1=23:
  b0 (v0 <= v1): true
  b1 (v1 <= v0): false
  Result: CORRECT
```

## Technical Details

### Field Operations
- Prime field modulus: (2^61 - 1)
- 64-bit field elements with modular arithmetic
- Support for addition, subtraction, multiplication

### Bit Decomposition
- Big-endian bit order (MSB first)
- Configurable bit length (default: 32 bits)
- Conversion between integers and bit vectors

### Security Parameters
- Security parameter λ = 128 bits
- Field size: 61 bits
- Maximum input size: 32 bits

## Limitations and Notes

1. **Simulation**: This implementation simulates network communication
2. **Semi-honest only**: Does not include malicious security
3. **No optimizations**: Focus on correctness over performance
4. **Single-threaded**: No parallelization implemented

## Extensions

To extend this implementation:
1. Add network communication for real multi-party execution
2. Implement malicious security (Protocol 4.3)
3. Add performance optimizations
4. Support larger input sizes
5. Integrate with real cryptographic libraries (e.g., EMP-toolkit)

## References

- Original paper: "Prime Match: A Privacy-Preserving Inventory Matching System" (USENIX Security 2023)
- Protocol 4.2: Semi-honest secure comparison protocol
- Algorithm 1: ComparisonInitial (Section 4.2)
- Algorithm 2: ComparisonFinal (Section 4.2)