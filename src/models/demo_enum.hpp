#pragma once

#include <string>
#include <iostream>

namespace demo_enum
{
    enum Vehicles
    {
        car,
        bus,
        truck,
        train,
        metro,
        bike,
    };
    std::string get_vehicle_value(Vehicles vehicle)
    {
        std::string value = "";
        switch (vehicle)
        {
        case Vehicles::car:
            value = "car";
            break;
        case Vehicles::bus:
            value = "bus";
            break;
        case Vehicles::truck:
            value = "truck";
            break;
        case Vehicles::train:
            value = "train";
            break;
        case Vehicles::metro:
            value = "metro";
            break;
        case Vehicles::bike:
            value = "bike";
            break;
        default:
            break;
        }
        return value;
    }
}