#pragma once
#include "Vehicle.h"
#include <compare>
class VehicleList
{
    private:
        Vehicle** vehicles;
        int capacity;
        int countOfVehicles;
        bool searchVehicleByRegNumber(const char* registrationNumber);
        void resize();
        void free();
        void copyFrom(const VehicleList& list);
        void moveFrom(VehicleList&& list);
    public:
        auto operator<=>(const VehicleList& other);
        VehicleList(int capacity);
        ~VehicleList();
        VehicleList& operator+=(const Vehicle& vehicle);
        VehicleList& operator-=(const Vehicle& vehicle);
        explicit operator bool() const;
        friend std::ostream& operator<<(std::ostream& os,const VehicleList& vehicleList);
        const Vehicle& operator[](int index) const;
        int operator()(const char* input);
        Vehicle& operator[](int index);
        int getCapacity();
        int size();
        bool isFreeSlot(int pos);
        bool isEmpty();
        Vehicle* find(const char* reg);
};

