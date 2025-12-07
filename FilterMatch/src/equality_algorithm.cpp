#include "equality_algorithm.hpp"

uint32_t EqualityAlgorithm::equality_initial(uint32_t v0, uint32_t v1) {
    uint64_t d = v0 ^ v1;
    BitVector bits(VECTOR_SIZE_BITS);

    bits = int_to_bit_vector(d);

    bits = random_permutate_bit_vector(bits, SEED);

    d = bit_vector_to_int(bits);

    return d;
}

uint8_t EqualityAlgorithm::equality_final(uint32_t d) {
    bool e = false;
    BitVector bits = int_to_bit_vector(d);

    for(bool b : bits) {
        if(b == 1) {
            e = true;
            break;
        }
    }

    return e;
}