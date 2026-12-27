#include "neuronix/line_fit.hpp"

#include <cmath>

namespace neuronix {

std::optional<LineFit> fit_line(const std::vector<Point2D>& points) {
    if (points.size() < 2) return std::nullopt;

    double sum_x = 0.0;
    double sum_y = 0.0;

    for (const auto& point : points) {
        if (!std::isfinite(point.x) || !std::isfinite(point.y)) return std::nullopt;
        sum_x += point.x;
        sum_y += point.y;
    }

    const double count = static_cast<double>(points.size());
    const double mean_x = sum_x / count;
    const double mean_y = sum_y / count;

    double numerator = 0.0;
    double denominator = 0.0;

    for (const auto& point : points) {
        const double dx = point.x - mean_x;
        numerator += dx * (point.y - mean_y);
        denominator += dx * dx;
    }

    if (denominator <= 1e-12) return std::nullopt;

    const double slope = numerator / denominator;
    const double intercept = mean_y - slope * mean_x;

    if (!std::isfinite(slope) || !std::isfinite(intercept)) return std::nullopt;
    return LineFit{slope, intercept};
}

} // namespace neuronix
