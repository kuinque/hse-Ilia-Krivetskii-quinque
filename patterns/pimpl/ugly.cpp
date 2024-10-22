#include "ugly.h"
#include "bad.h"

#include <vector>
#include <memory>

struct SplineImpl {
public:
    // Build a spline through points (x[0], y[0]), (x[1], y[1]).
    SplineImpl(const std::vector<double>& x, const std::vector<double>& y, double a, double b)
        : x_(x), y_(y), a_(a), b_(b), y2_() {
        y2_.resize(x.size());
        mySplineSnd(x_.data(), y_.data(), x_.size(), a_, b_, y2_.data());
    }
    double Interpolate(double x) {
        double y;
        mySplintCube(x_.data(), y_.data(), y2_.data(), x_.size(), x, &y);
        return y;
    }

private:
    std::vector<double> x_;
    std::vector<double> y_;
    double a_;
    double b_;
    std::vector<double> y2_;
};

Spline::Spline(const std::vector<double>& x, const std::vector<double>& y, double a, double b)
    : impl_(new SplineImpl(x, y, a, b)) {};

double Spline::Interpolate(double x) {
    return impl_->Interpolate(x);
}
