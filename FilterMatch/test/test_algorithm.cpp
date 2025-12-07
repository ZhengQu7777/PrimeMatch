#include <gtest/gtest.h>
#include "utils.hpp"
#include "comparison_algorithm.hpp"
#include "equality_algorithm.hpp"

class AlgorithmTest : public ::testing::Test {
protected:
    EqualityAlgorithm equality_algorithm_;
    ComparisonAlgorithm comparison_algorithm_;

    void AssertBooleanVectorsEqual(uint32_t vec1, uint32_t vec2) {
        EXPECT_EQ(vec1, vec2);
    }

    void AssertFieldVectorsEqual(const FieldVector& vec1, const FieldVector& vec2) {
        ASSERT_EQ(vec1.size(), vec2.size());
        for (size_t i = 0; i < vec1.size(); ++i) {
            EXPECT_EQ(vec1[i], vec2[i]);
        }
    }
};

TEST_F(AlgorithmTest, ShareAndReconstruct) {

    BooleanShares bool_shares = share_value(1234567890);

    uint32_t reconstructed_bool_vector = reconstruct_value(bool_shares.s0, bool_shares.s1);

    AssertBooleanVectorsEqual(reconstructed_bool_vector, 1234567890);

    FieldVector original_vector = int_to_field_vector(1234567890);

    AdditiveShares additive_shares = share_field_vector(original_vector);

    FieldVector reconstructed_vector = reconstruct_field_vector(additive_shares.s0, additive_shares.s1);

    AssertFieldVectorsEqual(original_vector, reconstructed_vector);
}


TEST_F(AlgorithmTest, ComparisonLogic) {
    for(int i = 0; i < 100; ++i) {
        uint32_t val0 = generate_random_value();
        uint32_t val1 = generate_random_value();

        FieldVector v0 = int_to_field_vector(val0);
        FieldVector v1 = int_to_field_vector(val1);

        AdditiveShares add_shares0 = share_field_vector(v0);
        AdditiveShares add_shares1 = share_field_vector(v1);

        FieldVector comparison_initial_result0 = comparison_algorithm_.comparison_initial0(add_shares0.s1, add_shares1.s0);
        FieldVector comparison_initial_result1 = comparison_algorithm_.comparison_initial1(add_shares0.s0, add_shares1.s1);


        FieldVector comparison_initial_result = reconstruct_field_vector(comparison_initial_result0, comparison_initial_result1);
    
        bool final_result = comparison_algorithm_.comparison_final(comparison_initial_result);

        EXPECT_EQ(final_result, val0 <= val1);
    }
}

TEST_F(AlgorithmTest, EqualityLogic) {
    for(int i = 0; i < 100; ++i) {
        uint32_t val0 = generate_random_value();
        uint32_t val1 = generate_random_value();

        BooleanShares add_shares0 = share_value(val0);
        BooleanShares add_shares1 = share_value(val1);

        uint32_t initial_result0 = equality_algorithm_.equality_initial(add_shares0.s1, add_shares1.s0);
        uint32_t initial_result1 = equality_algorithm_.equality_initial(add_shares0.s0, add_shares1.s1);

        uint32_t d_reconstructed = reconstruct_value(initial_result0, initial_result1);

        bool final_result = equality_algorithm_.equality_final(d_reconstructed);

        EXPECT_EQ(final_result, val0 != val1);
    }
    for(int i = 0; i < 100; ++i) {
        uint32_t val0 = generate_random_value();
        uint32_t val1 = val0;

        BooleanShares add_shares0 = share_value(val0);
        BooleanShares add_shares1 = share_value(val1);

        uint32_t equality_initial_result0 = equality_algorithm_.equality_initial(add_shares0.s1, add_shares1.s0);
        uint32_t equality_initial_result1 = equality_algorithm_.equality_initial(add_shares0.s0, add_shares1.s1);

        uint32_t equality_initial_result = reconstruct_value(equality_initial_result0, equality_initial_result1);

        bool equality_final_result = equality_algorithm_.equality_final(equality_initial_result);

        EXPECT_EQ(equality_final_result, 0);
    }
    
}
