#include <boost/format.hpp>
#include "timestep.hpp"

void test2() {
        {
        TimeHour<> increment;
        increment.setHour(1.0/1000.0, HourUnits<>::one_thousandth);
        std::cout << "increment.getHour() = " << increment.getHour() << "\n";
        std::cout << "increment.getHourI() = " << increment.getHourI() << "\n";
        std::cout << "increment.getSeconds() = " << increment.getSeconds() << "\n";
        std::cout << "\n";


        increment.setHour(HourUnits<>::one_thousandth_hr, HourUnits<>::one_thousandth);
        std::cout << "increment.getHour() = " << increment.getHour() << "\n";
        std::cout << "increment.getHourI() = " << increment.getHourI() << "\n";
        std::cout << "increment.getSeconds() = " << increment.getSeconds() << "\n";
        std::cout << "\n";


        BoundHour<> end;
        end.setDivisorHr(HourUnits<>::one_thousandth);
        end.setHour(0.002);
        std::cout << "end.getHour() = " << end.getHour() << "\n";
        std::cout << "end.getHourI() = " << end.getHourI() << "\n";
        std::cout << "\n";


        TimeHour<> start;
        start.setDivisorHr(HourUnits<>::one_thousandth);
        start.setHour(0.00);
        std::cout << "start.getHour() = " << start.getHour() << "\n";
        std::cout << "start.getHourI() = " << start.getHourI() << "\n";
        std::cout << "\n";
        std::cout << "end.getHourI() = " << end.getHourI() << "\n";

        // doing loop
        for (int i = 0; start.getHourI() <= end.getHourI(); ++i) {
            std::cout << "i = " << i << "\n";
            std::cout << "start.getHour() = " << start.getHour() << "\n";
            std::cout << "start.getHourI() = " << start.getHourI() << "\n";
            std::cout << "end.getHourI() = " << end.getHourI() << "\n";
            auto new_time = start.getHourI() + increment.getHourI();
            start.setHourI(new_time);
        }
        std::cout << "end\n\n";
    }



    TimeHour<> increment;
    increment.setHour(1.0/10000.0, HourUnits<>::ten_thousandth);
    std::cout << "increment.getHour() = " << increment.getHour() << "\n";
    std::cout << "increment.getHourI() = " << increment.getHourI() << "\n";
    std::cout << "increment.getSeconds() = " << increment.getSeconds() << "\n";
    std::cout << "\n";


    increment.setHour(HourUnits<>::ten_thousandth_hr, HourUnits<>::ten_thousandth);
    std::cout << "increment.getHour() = " << increment.getHour() << "\n";
    std::cout << "increment.getHourI() = " << increment.getHourI() << "\n";
    std::cout << "increment.getSeconds() = " << increment.getSeconds() << "\n";
    std::cout << "\n";


    BoundHour<> end;
    end.setDivisorHr(HourUnits<>::ten_thousandth);
    end.setHour(0.002);
    std::cout << "end.getHour() = " << end.getHour() << "\n";
    std::cout << "end.getHourI() = " << end.getHourI() << "\n";
    std::cout << "\n";


    TimeHour<> start;
    start.setDivisorHr(HourUnits<>::ten_thousandth);
    start.setHour(0.001);
    std::cout << "start.getHour() = " << start.getHour() << "\n";
    std::cout << "start.getHourI() = " << start.getHourI() << "\n";
    std::cout << "\n";

    // doing loop
    for (int i = 0; start.getHourI() <= end.getHourI(); ++i) {
        std::cout << "i = " << i << "\n";
        std::cout << "start.getHour() = " << start.getHour() << "\n";
        std::cout << "start.getHourI() = " << start.getHourI() << "\n";
        auto new_time = start.getHourI() + increment.getHourI();
        start.setHourI(new_time);
    }

}