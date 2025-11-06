// timestep.hpp
#pragma once
#include <type_traits>
#include <cmath>

#include <boost/math/special_functions.hpp>

template<typename Ftype = float>
struct HourUnits {
    static_assert(std::is_floating_point_v<Ftype>, "Ftype must be floating-point type");

    static constexpr Ftype seconds_per_hr = static_cast<Ftype>(3600.0);
    static constexpr Ftype one_thousand   = static_cast<Ftype>(1000.0);
    static constexpr Ftype ten_thousandth   = static_cast<Ftype>(10000.0);
    static constexpr Ftype one_thousand_hr   = static_cast<Ftype>(1.0 / 1000.0);
    static constexpr Ftype ten_thousandth_hr   = static_cast<Ftype>(1.0 / 10000.0);
};

template<class Ftype = float, class Itype = int>
struct TimePair {
    static_assert(std::is_arithmetic_v<Ftype>, "Ftype must be arithmetic");
    static_assert(std::is_arithmetic_v<Itype>, "Itype must be arithmetic");

    Ftype ftime {static_cast<Ftype>(0)};
    Itype itime {static_cast<Itype>(0)};

    TimePair() = default;
    TimePair(const Ftype ftime, const Itype itime)
        : ftime(ftime), itime(itime)
    {}
    ~TimePair() = default;
};

template<class Ftype = float, class Itype = int>
struct BoundHour : protected TimePair<Ftype, Itype> {
    static_assert(std::is_floating_point_v<Ftype>, "Ftype must be floating-point type");
    static_assert(std::is_integral_v<Itype>, "Itype must be integral type");

    BoundHour(const Ftype hour, const Ftype hr_divisor) 
        : TimePair<Ftype, Itype>(static_cast<Ftype>(0) , static_cast<Itype>(0)) {
        this->setHour(hour, hr_divisor);
    }
    BoundHour() = default;
    ~BoundHour() = default;

    Ftype getHour() const {
        return this->ftime;
    }
    void setHour(const Ftype hour, const Ftype hr_divisor) {
        if (hour > 0) {
            this->ftime = hour;
            this->itime = boost::math::iround(hour * hr_divisor);
        }
    }
    Itype getHouri() const {
        return this->itime;
    }
};

template<class Ftype = float, class Itype = int>
struct IncrementHour : protected TimePair<Ftype, Itype> {
    static_assert(std::is_floating_point_v<Ftype>, "Ftype must be floating-point type");
    static_assert(std::is_integral_v<Itype>, "Itype must be integral type");

protected:
    Ftype divisor_hr {HourUnits<Ftype>::one_thousand};

public:
    IncrementHour() = default;
    ~IncrementHour() = default;
    
    Ftype getDivisorHr() const {
        return this->divisor_hr;
    }
    void setDivisorHr(const Ftype divisor_hr) {
        this->divisor_hr = divisor_hr;
    }
    Ftype getIncrementHr() const {
        return this->ftime;
    };
    void setIncrementHr(const Ftype hours, const Ftype divisor_hr = static_cast<Ftype>(0.0)) {
        if (divisor_hr) this->setDivisorHr(divisor_hr);

        this->ftime = hours;
        this->itime = boost::math::iround(hours * this->divisor_hr);
    }
    Itype getIncrementHrI() const {
        return this->itime;
    }
    void setIncrementHrI(const Itype hoursi, const Ftype divisor_hr = static_cast<Ftype>(0.0)) {
        if (divisor_hr) this->setDivisorHr(divisor_hr);

        this->ftime = static_cast<Ftype>(hoursi) / this->divisor_hr;
        this->itime = hoursi;
    }
    Ftype getIncrementSec() const {
        return this->ftime * HourUnits<Ftype>::seconds_per_hr;
    };
    void setIncrementSec(const Ftype seconds, const Ftype divisor_hr = static_cast<Ftype>(0.0)) {
        if (divisor_hr) this->setDivisorHr(divisor_hr);
        
        this->ftime = ((seconds * this->divisor_hr) / HourUnits<Ftype>::seconds_per_hr) / this->divisor_hr;
        this->itime = boost::math::iround((seconds * this->divisor_hr) / HourUnits<Ftype>::seconds_per_hr);
    }

};

template<class Ftype = float, class Itype = int>
struct Timestep {
    BoundHour<Ftype, Itype> start;
    BoundHour<Ftype, Itype> end {static_cast<Ftype>(1.0), HourUnits<Ftype>::one_thousand};
    IncrementHour<Ftype, Itype> increment;
    

    Timestep() = default;
    ~Timestep() = default;
};