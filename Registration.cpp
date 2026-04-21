#include "Registration.h"
#include <iostream>
bool Registration::checkRegistrationNumber(const char* registrationNumber) {
	int countOfDigits = 0;
	int countOfLetters = 0;
	while (*registrationNumber != '\0')
	{
		if (*registrationNumber >= '0' && *registrationNumber <= '9')
		{
			countOfDigits++;
		}
		else if (*registrationNumber >= 'a' && *registrationNumber <= 'z')
		{
			countOfLetters++;
		}
		else if (*registrationNumber >= 'A' && *registrationNumber <= 'Z')
		{
			countOfLetters++;
		}
		registrationNumber++;
	}
	if (countOfDigits == 4)
	{
		if (countOfLetters == 3 || countOfLetters == 4)
		{
			return true;
		}
	}

	return false;
}

Registration::Registration(const char* registrationNumber)
{
	setRegistrationNumber(registrationNumber);
}

Registration::~Registration()
{
	free();
}

void Registration::setRegistrationNumber(const char* registrationNumber)
{
	int sizeOfArray = strlen(registrationNumber);

	if (checkRegistrationNumber(registrationNumber))
	{
		this->registrationNumber = new char[sizeOfArray + 1];

		strcpy(this->registrationNumber,registrationNumber);
	}
	else {
		std::cout << "Nevalidni danni" << std::endl;
		return;
	}
}
Registration::Registration(const Registration& other)
{
	copyFrom(other);
}
Registration::Registration(Registration&& other)
{
	moveFrom(std::move(other));
}
Registration& Registration::operator=(const Registration& other)
{
	if (this == &other)
	{
		return *this;
	}
	free();
	copyFrom(other);
	return *this;
}
Registration& Registration::operator=(Registration&& other)
{
	if (this == &other)
	{
		return *this;
	}
	free();
	moveFrom(std::move(other));
	return *this;
}

const char* Registration::getRegistrationString() const
{
	return this->registrationNumber;
}

auto Registration::operator<=>(const Registration& other)
{
	return this->registrationNumber <=> other.registrationNumber;
}
void Registration::free() {

	delete[] registrationNumber;

}

void Registration::copyFrom(const Registration& other)
{
	int sizeOfArray = strlen(other.registrationNumber);

	this->registrationNumber = new char[sizeOfArray + 1];

	strcpy(this->registrationNumber,other.registrationNumber);
}

void Registration::moveFrom(Registration&& other)
{
	this->registrationNumber = other.registrationNumber;

	other.registrationNumber = nullptr;
}

std::ostream& operator<<(std::ostream& os, const Registration& other)
{
	os << other.registrationNumber << std::endl;
}
