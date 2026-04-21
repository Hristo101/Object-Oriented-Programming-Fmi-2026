#include <compare>
#include <iostream>
#pragma once
class Registration
{
    private:
    	char* registrationNumber;
        void free();
        void copyFrom(const Registration& other);
        void moveFrom(Registration&& other);
        bool checkRegistrationNumber(const char* registrationNumber);

    public:
        Registration(const char* registrationNumber);
        ~Registration();
        void setRegistrationNumber(const char* registrationNumber);
        Registration(const Registration& other);
        Registration(Registration&& other);
        Registration& operator=(const Registration& other);
        Registration& operator=(Registration&& other);
        friend std::ostream& operator<<(std::ostream& os, const Registration& registration);
        auto operator<=>(const Registration& other);
        const char* getRegistrationString() const;
};

