#include "common_types.hpp"

namespace prime_match {
    
class ComparisonAlgorithms {
public:
    ComparisonAlgorithms() = default;
    ~ComparisonAlgorithms() = default;    

    struct InitialResult{
        FieldVector d0;
        FieldVector d1;
    };
    
    InitialResult comparison_initial(const FieldVector& v0_shares, const FieldVector& v1_shares);

    ComparisonResult commparison_final(const FieldVector& d0, const FieldVector& d1);
}
}