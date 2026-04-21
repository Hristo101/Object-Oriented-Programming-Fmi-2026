#include "Vehicle.h"
#include <iostream>
void Vehicle::free() {
	delete[] description;
	year = 0;
	hoursePower = 0;
}

void Vehicle::copyFrom(const Vehicle& other)
{
	int sizeOfDescription = strlen(other.description);
	this->description = new char[sizeOfDescription + 1];

	strcmp(this->description, other.description);

	this->registration = other.registration;
	this->year = other.year;
	this->hoursePower = other.hoursePower;
	this->registration = other.registration;
}

void Vehicle::moveFrom(Vehicle&& other)
{
	this->description = other.description;
	this->hoursePower = other.hoursePower;
	this->registration = other.registration;
	this->year = other.year;

	other.description = nullptr;
	other.year = 0;
	other.hoursePower = 0;
	other.registration = nullptr;
}

Vehicle::Vehicle(const char* registrationNumber, const char* description, int year, int hoursePower) : registration(registrationNumber)
{
	setDescription(description);
	this->year = year;
	this->hoursePower = hoursePower;
}

Vehicle::~Vehicle()
{
	free();
}

Vehicle::Vehicle(const Vehicle& other) : registration(other.registration)
{ 
	copyFrom(other);
}

Vehicle::Vehicle(Vehicle&& other) : registration(other.registration)
{
	moveFrom(std::move(other));
}

const char* Vehicle::getRegNumber() const
{
	return this->registration.getRegistrationString();
}

Vehicle& Vehicle::operator=(const Vehicle& other)
{
	if (this == &other)
	{
		return *this;
	}
	free();
	copyFrom(other);
}

Vehicle& Vehicle::operator=(Vehicle&& other)
{
	if (this == &other)
	{
		return *this;
	}
	free();
	moveFrom(std::move(other));

}

void Vehicle::setDescription(const char* description)
{
	if (description == nullptr)
	{
		std::cout << "Nevalidni danni" << std::endl;
		return;
	}

	int sizeOfDescription = strlen(description);

	this->description = new char[sizeOfDescription + 1];

	strcmp(this->description,description);
}

auto Vehicle::operator<=>(const Vehicle& other)
{
	auto result = this->year <=> other.year;

	if (result == 0)
	{
		return this->hoursePower <=> other.hoursePower;
	}

	return result;
}

std::ostream& operator<<(std::ostream& os, const Vehicle& vehicle)
{
	os << vehicle.registration << " " << vehicle.description << " " << vehicle.year << " " << vehicle.hoursePower << std::endl;

	return os;
}
