#include <iostream>
#include <boost/format.hpp>
#include "timestep.hpp"

// static bool once = true;

int main() {
    Timestep<> timestep;
    timestep.end.setHour(1.0);
    timestep.increment.setHour(HourUnits<>::one_thousandth_hr);

    while(timestep.curtime.getHourI() <= timestep.end.getHourI()) {
        static boost::format fmt("THR: %5.8f, TSEC: %5.8f, TSTEPSEC %5.8f, TSTEPHR %5.8f\n");
        std::cout << "OUTERTICK: "
                  << fmt 
                  % timestep.curtime.getHour() 
                  % timestep.curtime.getSeconds()
                  % timestep.increment.getSeconds()
                  % timestep.increment.getHour();

        const auto lastTime = timestep.curtime.getHour();

        const auto newtimeI = timestep.curtime.getHourI() 
                            + timestep.increment.getHourI();
        timestep.curtime.setHourI(newtimeI);

        // // check if this next step would overshoot the end time
        // if (timestep.curtime.getHourI() > timestep.end.getHourI()) {
        //     auto remaining = std::abs(timestep.end.getHour() - timestep.curtime.getHour());
        //     timestep.increment.setHour(std::min(remaining, HourUnits<>::one_thousandth_hr));
        //     timestep.curtime.setHour(lastTime);
        //     const auto newtimeI = timestep.curtime.getHourI() 
        //                     + timestep.increment.getHourI();
        //     timestep.curtime.setHourI(newtimeI);
        //     std::cout << "Adjusted last step to " << remaining * 3600.0 << " seconds\n";
        // }

        // we do a subtick timestep
        Timestep<double, int> subtick;
        subtick.setDivisorHr(HourUnits<double>::hundred_thousandth);
        subtick.increment.setHour(HourUnits<double>::hundred_thousandth_hr);
        // subtick.increment.setHour(timestep.increment.getHour() / 100);

        subtick.curtime.setHour(lastTime);
        subtick.end.setHour(timestep.curtime.getHour());

        while (subtick.curtime.getHourI() <= subtick.end.getHourI()) {
            break;
            std::cout << "\tSUBTICK: " 
                      << fmt 
                      % subtick.curtime.getHour()
                      % subtick.curtime.getSeconds()
                      % subtick.increment.getSeconds()
                      % subtick.increment.getHour();
            
            const auto newtime = subtick.curtime.getHourI()
                                + subtick.increment.getHourI();
            subtick.curtime.setHourI(newtime);
        }

        // timestep.increment.setHour(HourUnits<>::one_hundredth_hr);
        // timestep.increment.setHourI(10);
        // timestep.setDivisorHr(HourUnits<>::tenth);
        // if (once) {
        //     once = false;
        //     timestep.increment.setHour(HourUnits<>::tenth_hr);
        // }
    }


    return 0;
}