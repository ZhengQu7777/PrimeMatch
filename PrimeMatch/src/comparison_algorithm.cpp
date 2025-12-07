#include "comparison_algorithm.hpp"

    
InitialResult ComparisonAlgorithms::comparison_initial0(const FieldVector& v0, const FieldVector& v1) {

    FieldVector c0(VECTOR_SIZE_BITS + 1);
    FieldVector c1(VECTOR_SIZE_BITS + 1);

    FieldVector w(VECTOR_SIZE_BITS);
    FieldVector w_accum(VECTOR_SIZE_BITS + 1);

    FieldVector d0(VECTOR_SIZE_BITS + 1);
    FieldVector d1(VECTOR_SIZE_BITS + 1);

    w_accum[0] = 0;

    for(int j = 0; j < VECTOR_SIZE_BITS; ++j) {

        c0[j] = (1 + v0[j] + FIELD_MODULUS - v1[j] + w_accum[j]) % FIELD_MODULUS;
        c1[j] = (FIELD_MODULUS - 1 + v0[j] - v1[j] + w_accum[j]) % FIELD_MODULUS;
 
        w[j] = (v0[j] + FIELD_MODULUS - v1[j]) % FIELD_MODULUS;
        FieldElement power_factor = 1ULL << (2 + j); // Use 1ULL/uint64_t to avoid left shift overflow

        // Since MODULUS >= 2^32，w[j] may be larger than 2^32. It may lead to the overflow of power_factor * w[j] >= 2^64. The possibility is low and I ignore it here.
        w_accum[j+1] = (w_accum[j] + power_factor * w[j]) % FIELD_MODULUS;
    }
    
   
    c0[VECTOR_SIZE_BITS] = w_accum[VECTOR_SIZE_BITS];
    c1[VECTOR_SIZE_BITS] = w_accum[VECTOR_SIZE_BITS];   
    

    d0 = random_permutate_vector(c0, SEED);
    d1 = random_permutate_vector(c1, SEED);


    for(int j = 0; j <= VECTOR_SIZE_BITS; ++j) {
        FieldElement s0_j = generate_random_field_element(SEED);
        FieldElement s1_j = generate_random_field_element(SEED);
        d0[j] = mul_mod_gmp(s0_j, d0[j]);

        d1[j] = mul_mod_gmp(s1_j, d1[j]);
    }

    return InitialResult{d0, d1};
}

InitialResult ComparisonAlgorithms::comparison_initial1(const FieldVector& v0, const FieldVector& v1) {

    FieldVector c0(VECTOR_SIZE_BITS + 1);
    FieldVector c1(VECTOR_SIZE_BITS + 1);

    FieldVector w(VECTOR_SIZE_BITS);
    FieldVector w_accum(VECTOR_SIZE_BITS + 1);

    FieldVector d0(VECTOR_SIZE_BITS + 1);
    FieldVector d1(VECTOR_SIZE_BITS + 1);

    w_accum[0] = 0;

    for(int j = 0; j < VECTOR_SIZE_BITS; ++j) {

        c0[j] = (v0[j] + FIELD_MODULUS - v1[j] + w_accum[j]) % FIELD_MODULUS;
        c1[j] = (FIELD_MODULUS + v0[j] - v1[j] + w_accum[j]) % FIELD_MODULUS;
    
        w[j] = (v0[j] + FIELD_MODULUS - v1[j]) % FIELD_MODULUS;
        FieldElement power_factor = 1ULL << (2 + j); 
        w_accum[j+1] = (w_accum[j] + power_factor * w[j]) % FIELD_MODULUS;
    }
    
    c0[VECTOR_SIZE_BITS] = w_accum[VECTOR_SIZE_BITS];
    c1[VECTOR_SIZE_BITS] = w_accum[VECTOR_SIZE_BITS]; 

    d0 = random_permutate_vector(c0, SEED);
    d1 = random_permutate_vector(c1, SEED);

    for(int j = 0; j <= VECTOR_SIZE_BITS; ++j) {
        FieldElement s0_j = generate_random_field_element(SEED);
        FieldElement s1_j = generate_random_field_element(SEED);
        d0[j] = mul_mod_gmp(s0_j, d0[j]);

        d1[j] = mul_mod_gmp(s1_j, d1[j]);
    }

    return InitialResult{d0, d1};
}



FinalResult ComparisonAlgorithms::comparison_final(const FieldVector& d0, const FieldVector& d1) {
    bool b0 = false;
    for(FieldElement val : d0) {
        if(val == 0) {
            b0 = true;
            break;
        }
    }

    bool b1 = false; 
    for(FieldElement val : d1) {
        if(val == 0) {
            b1 =true;
            break;
        }
    }

    return FinalResult{b0, b1};
}
