// timestep.hpp
#pragma once
#include <type_traits>
#include <cmath>

#include <boost/math/special_functions.hpp>

template<typename Ftype = float>
struct HourUnits {
    static_assert(std::is_floating_point_v<Ftype>, "Ftype must be floating-point type");
    static constexpr Ftype seconds_per_hr = static_cast<Ftype>(3600.0);

    /*360 sec timestep*/
    static constexpr Ftype tenth   = static_cast<Ftype>(10.0); 
    /*360 sec timestep*/
    static constexpr Ftype tenth_hr   = static_cast<Ftype>(1.0 / 10.0);

    /*36 sec timestep*/
    static constexpr Ftype one_hundredth   = static_cast<Ftype>(100.0); 
    /*36 sec timestep*/
    static constexpr Ftype one_hundredth_hr   = static_cast<Ftype>(1.0 / 100.0);

    /*3.6 sec timestep*/
    static constexpr Ftype one_thousandth   = static_cast<Ftype>(1000.0); 
    /*3.6 sec timestep*/
    static constexpr Ftype one_thousandth_hr   = static_cast<Ftype>(1.0 / 1000.0);

    /*0.36 sec timestep 10 of 3.6 sec timestep*/
    static constexpr Ftype ten_thousandth   = static_cast<Ftype>(10000.0);
    /*0.36 sec timestep 10 of 3.6 sec timestep*/
    static constexpr Ftype ten_thousandth_hr   = static_cast<Ftype>(1.0 / 10000.0);

    /*0.036 sec timestep 100 of 3.6 sec timestep*/
    static constexpr Ftype hundred_thousandth   = static_cast<Ftype>(100000.0);
    /*0.036 sec timestep 100 of 3.6 sec timestep*/
    static constexpr Ftype hundred_thousandth_hr   = static_cast<Ftype>(1.0 / 100000.0);

    /*0.0036 sec timestep 1000 of 3.6 sec timestep */
    static constexpr Ftype one_millionth = static_cast<Ftype>(1000000.0);
    /*0.0036 sec timestep 1000 of 3.6 sec timestep*/
    static constexpr Ftype one_millionth_hr   = static_cast<Ftype>(1.0 / 1000000.0);
};

template<typename Ftype>
constexpr Ftype fine_divisor(Ftype coarse_divisor, int subticks_per_tick) {
    return coarse_divisor * subticks_per_tick;
}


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

    Ftype divisor_hr {HourUnits<Ftype>::one_thousandth};

    BoundHour(const Ftype hour, const Ftype divisor_hr) 
        : TimePair<Ftype, Itype>(static_cast<Ftype>(0) , static_cast<Itype>(0)) {
        this->setHour(hour, divisor_hr);
    }
    BoundHour() = default;
    ~BoundHour() = default;

    Ftype getDivisorHr() const {
        return this->divisor_hr;
    }
    void setDivisorHr(const Ftype divisor_hr) {
        this->divisor_hr = divisor_hr;
    }

    Ftype getHour() const {
        return this->ftime;
    }
    void setHour(const Ftype hour, const Ftype divisor_hr = static_cast<Ftype>(0)) {
        if (divisor_hr) this->setDivisorHr(divisor_hr);
        if (hour > 0) {
            this->ftime = hour;
            this->itime = boost::math::iround(hour * this->divisor_hr);
        }
    }
    Itype getHourI() const {
        return this->itime;
    }
    void setHourI(const Itype houri, const Ftype divisor_hr = static_cast<Ftype>(0.0)) {
        if (divisor_hr) this->setDivisorHr(divisor_hr);

        this->ftime = static_cast<Ftype>(houri) / this->divisor_hr;
        this->itime = houri;
    }
};

template<class Ftype = float, class Itype = int>
struct TimeHour : protected TimePair<Ftype, Itype> {
    static_assert(std::is_floating_point_v<Ftype>, "Ftype must be floating-point type");
    static_assert(std::is_integral_v<Itype>, "Itype must be integral type");

private:
    Ftype divisor_hr {HourUnits<Ftype>::one_thousandth};

public:
    TimeHour() = default;
    ~TimeHour() = default;
    
    Ftype getDivisorHr() const {
        return this->divisor_hr;
    }
    void setDivisorHr(const Ftype divisor_hr) {
        this->divisor_hr = divisor_hr;
    }
    Ftype getHour() const {
        return this->ftime;
    };
    void setHour(const Ftype hours, const Ftype divisor_hr = static_cast<Ftype>(0.0)) {
        if (divisor_hr) this->setDivisorHr(divisor_hr);

        this->ftime = hours;
        this->itime = boost::math::iround(hours * this->divisor_hr);
    }
    Itype getHourI() const {
        return this->itime;
    }
    void setHourI(const Itype houri, const Ftype divisor_hr = static_cast<Ftype>(0.0)) {
        if (divisor_hr) this->setDivisorHr(divisor_hr);

        this->ftime = static_cast<Ftype>(houri) / this->divisor_hr;
        this->itime = houri;
    }
    Ftype getSeconds() const {
        return this->ftime * HourUnits<Ftype>::seconds_per_hr;
    };
    void setSeconds(const Ftype seconds, const Ftype divisor_hr = static_cast<Ftype>(0.0)) {
        if (divisor_hr) this->setDivisorHr(divisor_hr);
        
        this->ftime = ((seconds * this->divisor_hr) / HourUnits<Ftype>::seconds_per_hr) / this->divisor_hr;
        this->itime = boost::math::iround((seconds * this->divisor_hr) / HourUnits<Ftype>::seconds_per_hr);
    }
};

template<class Ftype = float, class Itype = int>
struct Timestep {
    TimeHour<Ftype, Itype> curtime;
    
    BoundHour<Ftype, Itype> end {
        static_cast<Ftype>(1.0), 
        HourUnits<Ftype>::one_thousandth};
    
    TimeHour<Ftype, Itype> increment;

    Timestep() = default;
    ~Timestep() = default;

    void setDivisorHr(const Ftype divisor_hr) {
        this->curtime.setDivisorHr(divisor_hr);
        this->end.setDivisorHr(divisor_hr);
        this->increment.setDivisorHr(divisor_hr);
    }
};