#include "utils.hpp"


FieldVector int_to_field_vector(uint32_t value) {
    FieldVector field_vector(VECTOR_SIZE_BITS);

    for(int i = 0; i < VECTOR_SIZE_BITS; ++i) {
        field_vector[i] = static_cast<FieldElement>((value >> (VECTOR_SIZE_BITS - 1 - i) & 1));
    }

    return field_vector;
}


AdditiveShares share_field_vector(const FieldVector& field_vector) {
    AdditiveShares shares;

    for(FieldElement field_element : field_vector) {
        FieldElement s0 = generate_random_field_element();
        // The possibility of (field_element + FIELD_MODULUS >= 2^64) is low and I ignore it here.
        FieldElement s1 = (field_element >= s0) ? (field_element - s0) : (field_element + FIELD_MODULUS - s0); 
        shares.s0.push_back(s0);
        shares.s1.push_back(s1);
    }

    return shares;
}

FieldVector reconstruct_field_vector(const FieldVector& s0, const FieldVector& s1) {
    FieldVector reconstrcuted_field_vector(s0.size()); 

    for(int i = 0; i < s0.size(); ++i) {
        reconstrcuted_field_vector[i] = (s0[i] + s1[i]) % FIELD_MODULUS;
    }

    return reconstrcuted_field_vector;
}

uint32_t generate_random_value() {
    unsigned int seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();

    std::mt19937 generator(seed);

    std::uniform_int_distribution<uint64_t> distribution(std::numeric_limits<uint32_t>::min(), std::numeric_limits<uint32_t>::max());

    uint32_t random_value = distribution(generator);
    
    return random_value;
}


FieldElement generate_random_field_element() {
    uint64_t seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    std::mt19937 generator(seed);

    std::uniform_int_distribution<FieldElement> distribution(0, FIELD_MODULUS - 1);

    FieldElement random_field_element = distribution(generator);

    return random_field_element;
}

FieldElement generate_random_field_element(uint64_t seed) {
    std::mt19937 generator(seed);

    std::uniform_int_distribution<FieldElement> distribution(1, FIELD_MODULUS - 1);

    FieldElement random_field_element = distribution(generator);

    return random_field_element;
}

FieldVector random_permutate_vector(FieldVector field_vector, uint64_t seed) {
    std::mt19937 generator(seed);

    std::shuffle(field_vector.begin(), field_vector.end(), generator);
    return field_vector;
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

uint64_t send_additive_shares(int sock, const std::vector<FieldVector>& data_to_send) {
    std::vector<FieldElement> flat_buffer(data_to_send.size() * VECTOR_SIZE_BITS);
    char* buffer_ptr = reinterpret_cast<char*> (flat_buffer.data());

    for(int i = 0; i < data_to_send.size(); ++i) {
        auto start_it = flat_buffer.begin() + i * VECTOR_SIZE_BITS;
        std::copy(data_to_send[i].begin(), data_to_send[i].end(), start_it);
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

uint64_t receive_additive_shares(int sock, std::vector<FieldVector>& data_to_receive) {
    std::vector<FieldElement> flat_buffer(data_to_receive.size() * VECTOR_SIZE_BITS); 

    int received_bytes = recv(sock, flat_buffer.data(), flat_buffer.size() * sizeof(FieldElement), MSG_WAITALL);
    if(received_bytes <= 0) {
        return 0;
    }
    for(int i = 0; i < data_to_receive.size(); ++i) {
        auto start_it = flat_buffer.begin() + (i * VECTOR_SIZE_BITS);
        auto end_it = start_it + VECTOR_SIZE_BITS;
        data_to_receive[i] = FieldVector(start_it, end_it);
    }
    return received_bytes;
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

void print_field_vector(const std::string& name, const FieldVector& vec) {
    std::cout << name << " : [";
    for (int i = 0; i < vec.size(); ++i) {
        std::cout << vec[i] << (i == vec.size() - 1 ? "" : ", ");
    }
    std::cout << "]" << std::endl;
}