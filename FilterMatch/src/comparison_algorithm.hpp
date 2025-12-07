#pragma once

#include "utils.hpp"

class ComparisonAlgorithm {
public:

    FieldVector comparison_initial0(const FieldVector& v0, const FieldVector& v1);

    FieldVector comparison_initial1(const FieldVector& v0, const FieldVector& v1);
    
    bool comparison_final(const FieldVector& d);
};