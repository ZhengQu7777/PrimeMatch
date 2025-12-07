#include "comparison_algorithm.hpp"

FieldVector ComparisonAlgorithm::comparison_initial0(const FieldVector& v0, const FieldVector& v1) {
    FieldVector c(VECTOR_SIZE_BITS + 1);
    FieldVector d(VECTOR_SIZE_BITS + 1);
    FieldVector w(VECTOR_SIZE_BITS);
    FieldVector w_accum(VECTOR_SIZE_BITS + 1);

    w_accum[0] = 0;

    for(int j = 0; j < VECTOR_SIZE_BITS; ++j) {

        c[j] = (1 + v0[j] + FIELD_MODULUS - v1[j] + w_accum[j]) % FIELD_MODULUS;
        w[j] = (v0[j] + FIELD_MODULUS - v1[j]) % FIELD_MODULUS;
        FieldElement power_factor = 1ULL << (2 + j);
        w_accum[j+1] = (w_accum[j] + power_factor * w[j]) % FIELD_MODULUS;
    }

    c[VECTOR_SIZE_BITS] = w_accum[VECTOR_SIZE_BITS];
    d = random_permutate_field_vector(c, SEED);
    
    for(int i = 0; i <= VECTOR_SIZE_BITS; ++i) {
        FieldElement random_element = generate_random_field_element(SEED);

        d[i] = mul_mod_gmp(random_element, d[i]);
    }

    return d;
}

FieldVector ComparisonAlgorithm::comparison_initial1(const FieldVector& v0, const FieldVector& v1) {
    FieldVector c(VECTOR_SIZE_BITS + 1);
    FieldVector d(VECTOR_SIZE_BITS + 1);
    FieldVector w(VECTOR_SIZE_BITS);
    FieldVector w_accum(VECTOR_SIZE_BITS + 1);

    w_accum[0] = 0;

    for(int j = 0; j < VECTOR_SIZE_BITS; ++j) {

        c[j] = (v0[j] + FIELD_MODULUS - v1[j] + w_accum[j]) % FIELD_MODULUS;
        w[j] = (v0[j] + FIELD_MODULUS - v1[j]) % FIELD_MODULUS;
        FieldElement power_factor = 1ULL << (2 + j);
        w_accum[j+1] = (w_accum[j] + power_factor * w[j]) % FIELD_MODULUS;
    }

    c[VECTOR_SIZE_BITS] = w_accum[VECTOR_SIZE_BITS];
    d = random_permutate_field_vector(c, SEED);
    
    for(int i = 0; i <= VECTOR_SIZE_BITS; ++i) {
        FieldElement random_element = generate_random_field_element(SEED);

        d[i] = mul_mod_gmp(random_element, d[i]);
    }

    return d;
}

bool ComparisonAlgorithm::comparison_final(const FieldVector& d) {
    bool e = false;
    for(FieldElement val : d) {
        if(val == 0) {
            e = true;
            break;
        }
    }

    return e;
}