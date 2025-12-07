#pragma once

#include "utils.hpp"
    
class ComparisonAlgorithms { 
public:

    InitialResult comparison_initial0(const FieldVector& v0, const FieldVector& v1);

    InitialResult comparison_initial1(const FieldVector& v0, const FieldVector& v1);

    FinalResult comparison_final(const FieldVector& d0, const FieldVector& d1);
    
};
