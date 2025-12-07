#pragma once 

#include "common_types.hpp"

#include <random>
#include <chrono>
#include <algorithm>
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <gmp.h>

    
FieldVector int_to_field_vector(uint32_t value);

AdditiveShares share_field_vector(const FieldVector& field_vector);

FieldVector reconstruct_field_vector(const FieldVector& shares0, const FieldVector& shares1);

uint32_t generate_random_value();

FieldElement generate_random_field_element();
FieldElement generate_random_field_element(uint64_t seed);

FieldVector random_permutate_vector(FieldVector field_vector, uint64_t seed);

FieldElement mul_mod_gmp(FieldElement a, FieldElement b);

uint64_t send_additive_shares(int sock, const std::vector<FieldVector>& data_to_send);

uint64_t receive_additive_shares(int sock, std::vector<FieldVector>& data_to_receive);

uint64_t send_initial_results(int sock, const std::vector<InitialResult>& data_to_send);

uint64_t receive_initial_results(int sock, std::vector<InitialResult>& data_to_receive);

uint64_t send_final_results(int sock, const std::vector<uint8_t>& data_to_send);

uint64_t receive_final_results(int sock, std::vector<uint8_t>& data_to_receive);

void print_field_vector(const std::string&, const FieldVector& vec);