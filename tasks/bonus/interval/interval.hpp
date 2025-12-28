#pragma once

#include <algorithm>
#include <cfenv>

struct Interval {
    Interval(double value = 0) : lower_(value), upper_(value) {
    }

    Interval(double lower, double upper) : lower_(lower), upper_(upper) {
    }

    Interval operator+(const Interval& other) const {
        int mode = std::fegetround();

        std::fesetround(FE_DOWNWARD);
        volatile double lower = lower_ + other.lower_;

        std::fesetround(FE_UPWARD);
        volatile double upper = upper_ + other.upper_;

        std::fesetround(mode);
        return Interval(lower, upper);
    }

    Interval operator-() const {
        return Interval(-upper_, -lower_);
    }

    Interval operator-(const Interval& other) const {
        int mode = std::fegetround();

        std::fesetround(FE_DOWNWARD);

        volatile double lower = lower_ - other.upper_;

        std::fesetround(FE_UPWARD);
        volatile double upper = upper_ - other.lower_;

        std::fesetround(mode);
        return Interval(lower, upper);
    }

    Interval operator*(const Interval& other) const {
        int mode = std::fegetround();

        std::fesetround(FE_DOWNWARD);
        volatile double x1 = lower_ * other.lower_;
        volatile double x2 = lower_ * other.upper_;
        volatile double x3 = upper_ * other.lower_;
        volatile double x4 = upper_ * other.upper_;
        volatile double lower = std::min({x1, x2, x3, x4});

        std::fesetround(FE_UPWARD);
        volatile double y1 = lower_ * other.lower_;
        volatile double y2 = lower_ * other.upper_;
        volatile double y3 = upper_ * other.lower_;
        volatile double y4 = upper_ * other.upper_;
        volatile double upper = std::max({y1, y2, y3, y4});

        std::fesetround(mode);
        return Interval(lower, upper);
    }

    Interval operator/(double denom) const {
        if (denom > 0) {
            return Interval(lower_ / denom, upper_ / denom);
        } else {
            return Interval(upper_ / denom, lower_ / denom);
        }
    }

    Interval& operator+=(const Interval& other) {
        return *this = *this + other;
    }

    Interval& operator-=(const Interval& other) {
        return *this = *this - other;
    }

    Interval& operator*=(const Interval& other) {
        return *this = *this * other;
    }

    Interval& operator/=(double denom) {
        return *this = *this / denom;
    }

    double GetLower() const {
        return lower_;
    }

    double GetUpper() const {
        return upper_;
    }

  private:
    double lower_;
    double upper_;
};
