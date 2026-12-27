#pragma once

#include <optional>
#include <vector>

namespace neuronix {

struct Point2D {
    double x{};
    double y{};
};

struct LineFit {
    double slope{};
    double intercept{};
};

// Fits y = slope * x + intercept using ordinary least squares.
// Returns no result when fewer than two points are supplied or the x
// coordinates do not contain enough variation for this model.
std::optional<LineFit> fit_line(const std::vector<Point2D>& points);

} // namespace neuronix
