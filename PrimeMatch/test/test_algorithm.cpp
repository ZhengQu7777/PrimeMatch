#include <gtest/gtest.h>
#include "utils.hpp"
#include "comparison_algorithm.hpp"

class AlgorithmTest : public ::testing::Test {
protected:
    ComparisonAlgorithms comparison_algorithm_;

    void AssertFieldVectorsEqual(const FieldVector& vec1, const FieldVector& vec2) {
        ASSERT_EQ(vec1.size(), vec2.size());
        for (size_t i = 0; i < vec1.size(); ++i) {
            EXPECT_EQ(vec1[i], vec2[i]) << "Vectors differ at index " << i;
        }
    }
};

TEST_F(AlgorithmTest, ShareAndReconstruct) {

    FieldVector original_vector = int_to_field_vector(1234567890);

    AdditiveShares shares = share_field_vector(original_vector);
    FieldVector s0 = shares.s0;
    FieldVector s1 = shares.s1;

    FieldVector reconstructed_vector = reconstruct_field_vector(s0, s1);

    AssertFieldVectorsEqual(original_vector, reconstructed_vector);
}


TEST_F(AlgorithmTest, ComparisonLogic) {
    for(int i = 0; i < 100; ++i) {
        uint32_t val0 = generate_random_value();
        uint32_t val1 = generate_random_value();

        FieldVector v0 = int_to_field_vector(val0);
        FieldVector v1 = int_to_field_vector(val1);

        AdditiveShares shares0 = share_field_vector(v0);
        AdditiveShares shares1 = share_field_vector(v1);

        InitialResult initial_result0 = comparison_algorithm_.comparison_initial0(shares0.s1, shares1.s0);
        InitialResult initial_result1 = comparison_algorithm_.comparison_initial1(shares0.s0, shares1.s1);


        FieldVector d0_reconstructed = reconstruct_field_vector(initial_result0.d0, initial_result1.d0);
        FieldVector d1_reconstructed = reconstruct_field_vector(initial_result0.d1, initial_result1.d1);
    
        FinalResult final_result = comparison_algorithm_.comparison_final(d0_reconstructed, d1_reconstructed);

        EXPECT_EQ(final_result.b0, val0 <= val1);
        EXPECT_EQ(final_result.b1, val0 >= val1);
    }
}