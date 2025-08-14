#include <vector>
#include <cstdint>
#include <cstddef>

namespace prime_match{
    using FieldElement = uint8_t;
    using BitVector = std::vector<bool>;
    using FieldVector = std::vector<FieldElement>;

    constexpr size_t SECURITY_PARAMETER = 128;
    constexpr size_t FIELD_SIZE_BITS = 8;
    constexpr size_t FIELD_MODULUS = 251;

    constexpr size_t MAX_INPUT_BITS = 8;

    struct ComparisonResult {
        bool bo;
        bool b1;
    };

    template<typename T>
    struct AdditiveShare {
        T share0;
        T share1;

        AdditiveShare() = default;
        AdditiveShare(T s0, T s1): share0(s0), share1(s1) {}
    };

    using FieldShare = AdditiveShare<FieldElement>;
    using FieldShareVector = std::vector<FieldShare>;
}