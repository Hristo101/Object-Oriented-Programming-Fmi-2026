#define _CRT_SECURE_NO_WARNINGS
#include "Employee.h"
#include <iostream>

unsigned int Employee::idCounter = 0;
Employee::Employee()
{
	id = 0;
	salary = 0.0;
	name[0] = '\0';
	position[0] = '\0';
}
Employee::Employee(const char* name, const char* position, double salary)
{
	this->id = ++idCounter;
	setName(name);
	setPosition(position);
	setSalary(salary);
}

ErrorCode Employee::setName(const char* name)
{
	if (name == nullptr)
	{
		std::cout << "Invalid input" << std::endl;
		return ErrorCode::InvalidInput;
	}

	int sizeOfArray = strlen(name);

	if (sizeOfArray > 127)
	{
		std::cout << "Invalid size of array" << std::endl;
		return ErrorCode::InvalidInput;
	}

	strcpy(this->name,name);
	return ErrorCode::OK;
}
ErrorCode Employee::setPosition(const char* position)
{
	if (position == nullptr)
	{
		std::cout << "Invalid input" << std::endl;
		return ErrorCode::InvalidInput;
	}

	int sizeOfArray = strlen(position);

	if (sizeOfArray > 127)
	{
		std::cout << "Invalid size of array" << std::endl;
		return ErrorCode::InvalidInput;
	}

	strcpy(this->position, position);
	return ErrorCode::OK;
}

ErrorCode Employee::setSalary(double salary)
{
	if (salary < 0)
	{
		std::cout << "Invalid Input" << std::endl;
		return ErrorCode::InvalidInput;
	}

	this->salary = salary;

	return ErrorCode::OK;
}

const char* Employee::getName() const
{
	return this->name;
}

const char* Employee::getPosition() const
{
	return this->position;
}

int Employee::getId() const
{
	return id;
}

double Employee::getSalary() const
{
	return this->salary;
}

ErrorCode Employee::updateSalary(double amount)
{
	if (amount < 0)
	{
		std::cout << "Invalid input" << std::endl;

		return ErrorCode::InvalidInput;
	}

	this->salary += amount;

	return ErrorCode::OK;
}

int Employee::getLastId()
{
	return idCounter;
}

bool Employee::operator>(const Employee& other) const
{
	if (this->salary == other.salary)
	{
		return this->id > other.id;
	}

	return this->salary > other.salary;
}

bool Employee::operator<(const Employee& other) const
{
	if (this->salary == other.salary)
	{
		return this->id < other.id;
	}

	return this->salary < other.salary;
}

bool Employee::operator==(const Employee& other) const
{
	if (this->salary == other.salary)
	{
		return this->id == other.id;
	}

	return this->salary == other.salary;
}

std::ostream& operator<<(std::ostream& os, const Employee& employee)
{
	os << employee.id << " " << employee.name << " " << employee.position << " " << employee.salary << std::endl;
	return os;
}
Employee& Employee::operator++() {

	this->salary += this->salary * 0.1;

	return *this;
}
Employee Employee::operator++(int dummy) {

	Employee other = *this;

	++(*this);

	return other;
}