#pragma once
#include <compare>
#include "Registration.h"
class Vehicle
{
    private:
        Registration registration;
        char* description;
        int year;
        int hoursePower;
        void free();
        void copyFrom(const Vehicle& other);
        void moveFrom(Vehicle&& other);
    public:
        Vehicle(const char* registrationNumber,const char* description,int year,int hoursePower);
        ~Vehicle();
        Vehicle(const Vehicle& other);
        Vehicle(Vehicle&& other);
        const char* getRegNumber() const;
        Vehicle& operator=(const Vehicle& other);
        Vehicle& operator=(Vehicle&& other);
        void setDescription(const char* description);
        auto operator<=>(const Vehicle& other);
        friend std::ostream& operator<<(std::ostream& os,const Vehicle& vehicle);
};

