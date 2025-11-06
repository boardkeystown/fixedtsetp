#pragma once

#include <cmath>
constexpr const double SECONDS_PER_HOUR {3600.0};

class TimeIterator {
private:
    int start;   // seconds
    int end;     // seconds
    double step; // seconds
public:
    explicit TimeIterator(const int start, const int end, const int step) :
        start(start), end(end), step(step)
    {}
    ~TimeIterator() = default;
    TimeIterator &operator++() {
        this->start += this->step;
        return *this;
    }
    bool operator==(const TimeIterator &o) const {
        return this->start == o.end;
    }
    bool operator!=(const TimeIterator &o) const {
        return this->start <= o.end;
    }
    double operator*() const {
        return static_cast<double>(this->start) / SECONDS_PER_HOUR;
    }
};
class TimeRange {
private:
    double start_time {0.0}; // hours
    double end_time {0.0};   // hours
    double time_step {0.0};  // hours
    double time_step_sec {0.0}; // seconds
public:
   TimeRange(
        const double start_time,
        const double end_time,
        const double time_step
    ) :
        start_time(start_time),
        end_time(end_time),
        time_step(time_step),
        time_step_sec(time_step * SECONDS_PER_HOUR)
    {}
    ~TimeRange() = default;
    TimeIterator begin() const {
        return TimeIterator(
            0,
            std::ceil(this->end_time * SECONDS_PER_HOUR),
            std::ceil(this->time_step * SECONDS_PER_HOUR)
        );
    }
    TimeIterator end() const {
        return TimeIterator(
             std::ceil(this->end_time * SECONDS_PER_HOUR),
             std::ceil(this->end_time * SECONDS_PER_HOUR),
             std::ceil(this->time_step * SECONDS_PER_HOUR)
        );
    }
    double dtSeconds() const {
        return this->time_step_sec;
    }
    double dtHours() const {
        return this->time_step;
    }
};