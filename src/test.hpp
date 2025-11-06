#pragma once

#include "timestep.hpp"

void test() {
    BoundHour<> start;
    BoundHour<> end(1.0, HourUnits<>::one_thousandth);

    std::cout << "end = " << end.getHour() << "\n";
    std::cout << "iend = " << end.getHourI() << "\n";

    TimeHour<> increment;
    increment.setHour(0.001, HourUnits<>::one_thousandth);
    std::cout << "0.001 increment = " << increment.getHour() << "\n";
    std::cout << "1 increment = " << increment.getHourI() << "\n";
    std::cout << "3.6 increment = " << increment.getSeconds() << "\n";
    std::cout << "\n";

    increment.setHourI(1, HourUnits<>::one_thousandth);
    std::cout << "0.001 increment = " << increment.getHour() << "\n";
    std::cout << "1 increment = " << increment.getHourI() << "\n";
    std::cout << "3.6 increment = " << increment.getSeconds() << "\n";
    std::cout << "\n";


    increment.setSeconds(3.6, HourUnits<>::one_thousandth);
    std::cout << "0.001 increment = " << increment.getHour() << "\n";
    std::cout << "1 increment = " << increment.getHourI() << "\n";
    std::cout << "3.6 increment = " << increment.getSeconds() << "\n";
    std::cout << "\n";
}