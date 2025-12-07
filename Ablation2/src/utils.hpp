#pragma once

#include "common_types.hpp"

#include <random>
#include <chrono>
#include <algorithm> // support: shuffle()
#include <iostream>
#include <limits> // support: numeric_limits
#include <gmp.h> // support: mpz operations
#include <sys/socket.h>
#include <netinet/in.h>

FieldVector int_to_field_vector(uint32_t value);

BitVector int_to_bit_vector(uint32_t value);

uint32_t bit_vector_to_int(const BitVector& bits);

BooleanShares share_value(uint32_t value);

uint32_t reconstruct_value(uint32_t share0, uint32_t share1);

AdditiveShares share_field_vector(const FieldVector& field_vector);

FieldVector reconstruct_field_vector(const FieldVector& share0, const FieldVector& share1);

FieldElement mul_mod_gmp(FieldElement a, FieldElement b);

// used for send add_share_vector, comparison_initial_result_vector
uint64_t send_field_vector_vector(int sock, const std::vector<FieldVector>& data_to_send);

// used for receive add_share_vector, comparison_initial_result_vector
uint64_t recv_field_vector_vector(int sock, std::vector<FieldVector>& data_to_receive);

// used for send bool_shares_vector, equality_initial_result_vector
uint64_t send_value_vector(int sock, const std::vector<uint32_t>& data_to_send);

// used for receive bool_shares_vector, equality_initial_result_vector
uint64_t recv_value_vector(int sock, std::vector<uint32_t>& data_to_receive);

// used for send equality_final_result_vector, comparison_final_results_vector
uint64_t send_bool_vector(int sock, const std::vector<uint8_t>& data_to_send);

// used for receive equality_final_result_vector, comparison_final_results_vector
uint64_t recv_bool_vector(int sock, std::vector<uint8_t>& data_to_receive);


FieldVector random_permutate_field_vector(FieldVector field_vector, uint64_t seed);

BitVector random_permutate_bit_vector(BitVector bit_vector, uint64_t seed);

uint32_t generate_random_value();

FieldElement generate_random_field_element();

FieldElement generate_random_field_element(uint64_t seed);

uint64_t send_initial_results(int sock, const std::vector<InitialResult>& data_to_send);

uint64_t receive_initial_results(int sock, std::vector<InitialResult>& data_to_receive);

uint64_t send_final_results(int sock, const std::vector<uint8_t>& data_to_send);

uint64_t receive_final_results(int sock, std::vector<uint8_t>& data_to_receive);

FieldVector random_permutate_vector(FieldVector field_vector, uint64_t seed);