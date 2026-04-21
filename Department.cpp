#define _CRT_SECURE_NO_WARNINGS
#include "Department.h"
#include <iostream>
const Employee& Department::operator[](int index) const {

	return this->employees[index];
}

Employee& Department::operator[](int index)
{
	return this->employees[index];
}

Department& Department::operator()(int percentage)
{
	for (int i = 0; i < this->countOfEmployees; i++)
	{
		(*this)[i].updateSalary((percentage / 100.0) * (*this)[i].getSalary());
	}

	return *this;
}

void Department::free()
{
	delete[] name;
	delete[] employees;
}

void Department::copyFrom(const Department& dept)
{
	int size = strlen(dept.name);
	int sizeOfEmployeeArray = dept.capacity;
	name = new char[size + 1];
	strcpy(name,dept.name);

	employees = new Employee[sizeOfEmployeeArray];
	for (int i = 0; i < dept.countOfEmployees; i++)
	{
		employees[i] = dept.employees[i];
	}

	capacity = dept.capacity;
	countOfEmployees = dept.countOfEmployees;
}

void Department::moveFrom(Department&& dept)
{
	name = dept.name;
	employees = dept.employees;
	capacity = dept.capacity;
	countOfEmployees = dept.countOfEmployees;

	dept.name = nullptr;
	dept.employees = nullptr;
	dept.capacity = 0;
	dept.countOfEmployees = 0;
}

Department::Department()
{
	name = nullptr;
	employees = nullptr;
	capacity = 0;
	countOfEmployees = 0;
}

Department::Department(const char* name, int capacity)
{
	this->name = nullptr;
	this->employees = nullptr;
	this->countOfEmployees = 0;

	setName(name);
	setCapacity(capacity);
}

Department::~Department()
{
	free();
}

ErrorCode Department::setName(const char* name) {
	if (name == nullptr) return ErrorCode::InvalidInput;

	delete[] this->name; 
	this->name = new char[strlen(name) + 1]; 
	strcpy(this->name, name);
	return ErrorCode::OK;
}
ErrorCode Department::setCapacity(int capacity) {
	if (capacity < 0) return ErrorCode::InvalidInput;

	this->capacity = capacity;

	delete[] this->employees; 
	this->employees = new Employee[capacity];

	return ErrorCode::OK;
}

const char* Department::getDepartmentName() const
{
	return this->name;
}

Department::Department(Department& department)
{
	copyFrom(department);
}

Department& Department::operator=(Department& department)
{
	if (this == &department)
	{
		return *this;
	}
	free();
	copyFrom(department);

	return *this;
}

Department::Department(Department&& department)
{
	moveFrom(std::move(department));
}

Department& Department::operator=(Department&& department)
{
	if (*this == department)
	{
		return *this;
	}
	free();
	moveFrom(std::move(department));
}
bool Department::searchEmployeeById(int id,int& index) {

	for (int i = 0; i < countOfEmployees; i++)
	{
		if (employees[i].getId() == id)
		{
			index = i;
			return true;
		}
	}
	return false;
}

void Department::resize()
{
	int newCapacity = (this->capacity == 0) ? 2 : this->capacity * 2;

	Employee* newEmployees = new Employee[newCapacity];

	for (unsigned int i = 0; i < this->countOfEmployees; i++)
	{
		newEmployees[i] = this->employees[i];
	}

	delete[] this->employees;

	this->employees = newEmployees;
	this->capacity = newCapacity;
}

double Department::averageSalaryInDepartment() const
{
	double sum = 0;
	for (int i = 0; i < this->countOfEmployees; i++)
	{
		sum += this->employees[i].getSalary();
	}
	return sum / countOfEmployees;
}

ErrorCode Department::removeEmployee(int id)
{
	if (id < 0)
	{
		return ErrorCode::InvalidInput;
	}
	int indexOfSearchEmployee = 0;

	bool isFindId = searchEmployeeById(id, indexOfSearchEmployee);

	if (!isFindId)
	{
		return ErrorCode::NotFound;
	}

	for (int i = indexOfSearchEmployee; i < countOfEmployees - 1; i++)
	{
		Employee temp = employees[i];
		employees[i] = employees[i + 1];
		employees[i + 1] = temp;
	}

	countOfEmployees--;

	return ErrorCode::OK;
}

bool Department::operator>(const Department& other) const
{
	if (this->countOfEmployees == other.countOfEmployees)
	{
		return this->averageSalaryInDepartment() > other.averageSalaryInDepartment();
	}
	return this->countOfEmployees > other.countOfEmployees;
}

bool Department::operator<(const Department& other) const
{
	if (this->countOfEmployees == other.countOfEmployees)
	{
		return this->averageSalaryInDepartment() < other.averageSalaryInDepartment();
	}
	return this->countOfEmployees < other.countOfEmployees;
}

bool Department::operator==(const Department& other) const
{
	if (this->countOfEmployees == other.countOfEmployees)
	{
		return this->averageSalaryInDepartment() == other.averageSalaryInDepartment();
	}
	return this->countOfEmployees == other.countOfEmployees;
}

ErrorCode Department::addEmployee(const Employee* employee)
{
	if (employee == nullptr)
	{
		return ErrorCode::InvalidInput;
	}
	int index = 0;
	bool isInArray = searchEmployeeById(employee->getId(),index);

	if (isInArray)
	{
		return ErrorCode::Duplicate;
	}

	if (countOfEmployees == capacity)
	{
		this->resize();
	}

	this->employees[countOfEmployees++] = *employee;

	return ErrorCode::OK;
}

std::ostream& operator<<(std::ostream& os, const Department& department)
{
	os << department.name << " " << department.capacity << " " << department.countOfEmployees << std::endl;
	
	for (size_t i = 0; i < department.countOfEmployees; i++)
	{
		os << department.employees[i];
	}

	return os;
}

Department::operator bool() const
{
	return this->countOfEmployees > 0;
}