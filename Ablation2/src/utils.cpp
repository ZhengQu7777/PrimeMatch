#include "utils.hpp"

FieldVector int_to_field_vector(uint32_t value) {
    FieldVector field_vector(VECTOR_SIZE_BITS);

    for(int i = 0; i < VECTOR_SIZE_BITS; ++i) {
        field_vector[i] = static_cast<FieldElement>((value >> (VECTOR_SIZE_BITS - 1 - i) & 1));
    }

    return field_vector;
}

BitVector int_to_bit_vector(uint32_t value) {
    BitVector bits(VECTOR_SIZE_BITS);

    for(int i = 0; i < VECTOR_SIZE_BITS; ++i) {
        bits[i] = static_cast<bool>((value >> i) & 1);
    }

    return bits;
}

uint32_t bit_vector_to_int(const BitVector& bits) {
    uint64_t value = 0;

    for(int i = 0; i < VECTOR_SIZE_BITS; ++i) {
        if(bits[i]) {
            value |= (1ULL << i);
        }
    }

    return value;
}

BooleanShares share_value(uint32_t value) {
    BooleanShares bool_shares;
    uint32_t random_value =  generate_random_value();
    uint32_t shared_value =  value ^ random_value;
    bool_shares.s0 = random_value;
    bool_shares.s1 = shared_value;

    return bool_shares;
}

uint32_t reconstruct_value(uint32_t s0, uint32_t s1) {
    uint32_t reconstructed_boolean_vector = s0 ^ s1;

    return reconstructed_boolean_vector;
}

AdditiveShares share_field_vector(const FieldVector& my_field_vector) {
    AdditiveShares additive_shares;

    for(FieldElement field_element : my_field_vector) {
        FieldElement s0 = generate_random_field_element();
        FieldElement s1 = (field_element >= s0) ? (field_element - s0) : (field_element + FIELD_MODULUS - s0); 
        additive_shares.s0.push_back(s0);
        additive_shares.s1.push_back(s1);
    }
    
    return additive_shares;
}

FieldVector reconstruct_field_vector(const FieldVector& s0, const FieldVector& s1) {
    FieldVector reconstructed_field_vector(s0.size());

    for(int i = 0; i < s0.size(); ++i) {
        reconstructed_field_vector[i] = (s0[i] + s1[i]) % FIELD_MODULUS;
    }

    return reconstructed_field_vector;
}


FieldElement mul_mod_gmp(FieldElement a, FieldElement b) {
    mpz_t gmp_a, gmp_b, gmp_m, gmp_res;
    // initializes multiple mpz_t variables including allocating the memory 
    mpz_inits(gmp_a, gmp_b, gmp_m, gmp_res, NULL);

    mpz_import(gmp_a, 1, -1, sizeof(a), 0, 0, &a);
    mpz_import(gmp_b, 1, -1, sizeof(b), 0, 0, &b);
    mpz_import(gmp_m, 1, -1, sizeof(FIELD_MODULUS), 0, 0, &FIELD_MODULUS);
    
    mpz_mul(gmp_res, gmp_a, gmp_b);
    mpz_mod(gmp_res, gmp_res, gmp_m);

    FieldElement result = 0;
    mpz_export(&result, NULL, -1, sizeof(result), 0, 0, gmp_res);

    // the last argument NULL is mandatory, mpz_clears() stops relaesing memory when reading NULL;
    mpz_clears(gmp_a, gmp_b, gmp_m, gmp_res, NULL);

    return result;
}

uint64_t send_field_vector_vector(int sock, const std::vector<FieldVector>& data_to_send) {
    uint64_t field_vector_size = data_to_send[0].size();
    std::vector<FieldElement> flat_buffer(data_to_send.size() * field_vector_size);
    char* buffer_ptr = reinterpret_cast<char*>(flat_buffer.data());

    for(int i = 0; i < data_to_send.size(); ++i) {
        auto start_it = flat_buffer.begin() + i * field_vector_size;
        std::copy(data_to_send[i].begin(), data_to_send[i].end(), start_it);
    }

    int total_sent = 0;
    while(total_sent < flat_buffer.size() * sizeof(FieldElement)){
        int sent_bytes = send(sock, buffer_ptr + total_sent, flat_buffer.size() * sizeof(FieldElement) - total_sent, 0);
        if(sent_bytes <= 0) {
            return 0;
        }
        total_sent += sent_bytes;
    }
    return total_sent;
}

uint64_t recv_field_vector_vector(int sock, std::vector<FieldVector>& data_to_receive) {
    uint64_t field_vector_size = data_to_receive[0].size();
    std::vector<FieldElement> flat_buffer(data_to_receive.size() * field_vector_size);
    
    int received_bytes = recv(sock, flat_buffer.data(), flat_buffer.size() * sizeof(FieldElement), MSG_WAITALL);
    if(received_bytes <= 0) {
        return 0;
    }
    for(int i = 0; i < data_to_receive.size(); ++i) {
        auto start_it = flat_buffer.begin() + (i * field_vector_size);
        auto end_it = start_it + field_vector_size;
        data_to_receive[i] = FieldVector(start_it, end_it);
    }
    return received_bytes;
}


uint64_t send_value_vector(int sock, const std::vector<uint32_t>& data_to_send) {
    uint64_t total_sent = 0;
    uint64_t target_sent = data_to_send.size() * sizeof(uint32_t);
    const char* buffer_ptr = reinterpret_cast<const char*>(data_to_send.data());

    while(total_sent < target_sent) {
        int sent_bytes = send(sock, buffer_ptr + total_sent, target_sent - total_sent, 0);
        if(sent_bytes <= 0) {
            return 0;
        }
        total_sent += sent_bytes;
    }
    return total_sent;
}

uint64_t recv_value_vector(int sock, std::vector<uint32_t>& data_to_receive) {
    uint64_t target_received = data_to_receive.size() * sizeof(uint32_t);
    uint64_t received_bytes = recv(sock, data_to_receive.data(), target_received, MSG_WAITALL);
    if(received_bytes <= 0) {
        return 0;
    }
    return received_bytes;
}

uint64_t send_bool_vector(int sock, const std::vector<uint8_t>& data_to_send) {
    uint64_t total_sent = 0;
    uint64_t target_sent = data_to_send.size() * sizeof(uint8_t);
    while(total_sent < target_sent) {
        uint64_t sent_bytes = send(sock, data_to_send.data() + total_sent, target_sent - total_sent, 0);
        if(sent_bytes <= 0 ) {
            return 0;
        }
        total_sent += sent_bytes;
    }
    return total_sent;
}

uint64_t recv_bool_vector(int sock, std::vector<uint8_t>& data_to_receive) {
    uint64_t target_received = data_to_receive.size() * sizeof(uint8_t);
    uint64_t received_bytes = recv(sock, data_to_receive.data(), target_received, MSG_WAITALL);
    if(received_bytes <= 0) {
        return 0;
    }
    return received_bytes;
}

FieldVector random_permutate_field_vector(FieldVector field_vector, uint64_t seed) {
    std::mt19937 generator(seed);

    std::shuffle(field_vector.begin(), field_vector.end(), generator);
    return field_vector;
}  

BitVector random_permutate_bit_vector(BitVector bit_vector, uint64_t seed) {
    std::mt19937 generator(seed);

    std::shuffle(bit_vector.begin(), bit_vector.end(), generator);
    return bit_vector;
}  

uint32_t generate_random_value() {
    unsigned int seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();

    std::mt19937 generator(seed);

    std::uniform_int_distribution<uint64_t> distribution(std::numeric_limits<uint32_t>::min(), std::numeric_limits<uint32_t>::max());

    uint32_t random_value = distribution(generator);
    
    return random_value;
}

uint64_t generate_random_value(uint64_t seed) {
    std::mt19937 generator(seed);

    std::uniform_int_distribution<uint64_t> distribution(std::numeric_limits<uint32_t>::min(), std::numeric_limits<uint32_t>::max());

    uint64_t random_value = distribution(generator);
    
    return random_value;
}

FieldElement generate_random_field_element() {
    uint64_t seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    
    // a pseudorandom generator : produce a sequence based on the input seed. Same seeds lead to same squences.
    std::mt19937 generator(seed);

    std::uniform_int_distribution<FieldElement> distribution(0, FIELD_MODULUS - 1);

    // map a random to the interval [0, FIELD_MODULUS - 1] 
    FieldElement generate_random_field_element = distribution(generator);

    return generate_random_field_element;
}

FieldElement generate_random_field_element(uint64_t seed) {
    std::mt19937 generator(seed);

    std::uniform_int_distribution<FieldElement> distribution(1, FIELD_MODULUS - 1);

    FieldElement random_field_element = distribution(generator);

    return random_field_element;
}

uint64_t send_initial_results(int sock, const std::vector<InitialResult>& data_to_send) {
    std::vector<FieldElement> flat_buffer(2 * data_to_send.size() * (VECTOR_SIZE_BITS + 1));
    const char* buffer_ptr = reinterpret_cast<const char*> (flat_buffer.data());

    for(int i = 0; i < data_to_send.size(); ++i) {
        auto start_it = flat_buffer.begin() + i * (VECTOR_SIZE_BITS + 1) * 2;

        std::copy(data_to_send[i].d0.begin(), data_to_send[i].d0.end(), start_it);
        std::copy(data_to_send[i].d1.begin(), data_to_send[i].d1.end(), start_it + (VECTOR_SIZE_BITS + 1));
    }

    int total_sent = 0;
    while(total_sent < flat_buffer.size() * sizeof(FieldElement)) {
        int sent_bytes = send(sock, buffer_ptr + total_sent, flat_buffer.size() * sizeof(FieldElement) - total_sent, 0);
        if(sent_bytes <= 0) {
            return 0;
        }
        total_sent += sent_bytes;
    }
    return total_sent;
}



uint64_t receive_initial_results(int sock, std::vector<InitialResult>& data_to_receive) {
    std::vector<FieldElement> flat_buffer(2 * data_to_receive.size() * (VECTOR_SIZE_BITS + 1)); 

    int received_bytes = recv(sock, flat_buffer.data(), 2 * data_to_receive.size() * (VECTOR_SIZE_BITS + 1) * sizeof(FieldElement), MSG_WAITALL);
    if(received_bytes <= 0) {
        return 0;
    }
    for(int i = 0; i < data_to_receive.size(); ++i) {
        auto start_it = flat_buffer.begin() + 2 * i * (VECTOR_SIZE_BITS + 1);
        auto d0_start_it = start_it;
        auto d0_end_it = d0_start_it + (VECTOR_SIZE_BITS + 1);
        auto d1_start_it = d0_end_it;
        auto d1_end_it = d1_start_it + (VECTOR_SIZE_BITS + 1);

        data_to_receive[i].d0 = FieldVector(d0_start_it, d0_end_it);
        data_to_receive[i].d1 = FieldVector(d1_start_it, d1_end_it);
    }
    return received_bytes;
} 

uint64_t send_final_results(int sock, const std::vector<uint8_t>& data_to_send) {

    int total_sent = 0;
    while(total_sent < data_to_send.size() * sizeof(uint8_t)) {
        int sent_bytes = send(sock, data_to_send.data() + total_sent, data_to_send.size() * sizeof(uint8_t) - total_sent, 0);
        if(sent_bytes <= 0) {
            return 0;
        }
        total_sent += sent_bytes;
    }
    return total_sent;
}



uint64_t receive_final_results(int sock, std::vector<uint8_t>& data_to_receive) {

    int received_bytes = recv(sock, data_to_receive.data(), data_to_receive.size() * sizeof(uint8_t), MSG_WAITALL);
    if(received_bytes <= 0) {
        return 0;
    }

    return received_bytes;
} 

FieldVector random_permutate_vector(FieldVector field_vector, uint64_t seed) {
    std::mt19937 generator(seed);

    std::shuffle(field_vector.begin(), field_vector.end(), generator);
    return field_vector;
}  