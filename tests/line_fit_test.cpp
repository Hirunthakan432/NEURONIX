#include "neuronix/line_fit.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

namespace {
bool nearly_equal(double actual, double expected, double tolerance = 1e-6) {
    return std::abs(actual - expected) <= tolerance;
}
}

int main() {
    const std::vector<neuronix::Point2D> points{
        {0.0, 3.0}, {1.0, 5.0}, {2.0, 7.0}, {3.0, 9.0}
    };
    const auto fit = neuronix::fit_line(points);
    assert(fit.has_value());
    assert(nearly_equal(fit->slope, 2.0));
    assert(nearly_equal(fit->intercept, 3.0));

    const std::vector<neuronix::Point2D> same_x{
        {4.0, 1.0}, {4.0, 2.0}, {4.0, 3.0}
    };
    assert(!neuronix::fit_line(same_x).has_value());

    const std::vector<neuronix::Point2D> one_point{{1.0, 2.0}};
    assert(!neuronix::fit_line(one_point).has_value());

    std::cout << "All NEURONIX line-fit tests passed.\n";
    return 0;
}
