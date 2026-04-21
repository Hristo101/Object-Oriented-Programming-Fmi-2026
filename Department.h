#pragma once
#include <iostream>
#include "ErrorCode.h"
#include "Employee.h"
class Department
{ 
    private:
    	char* name;
    	Employee* employees;
    	unsigned int countOfEmployees;
    	unsigned int capacity;
        void free();
        void copyFrom(const Department& dept);
        void moveFrom(Department&& dept);
        bool searchEmployeeById(int id,int& index);
        void resize();
        double averageSalaryInDepartment() const;
    public:
        Department();
        Department(const char* name,int capacity);
        ~Department();
        ErrorCode setName(const char* name);
        ErrorCode setCapacity(int capacity);
        const char* getDepartmentName() const;
        Department(Department& department);
        Department& operator=(Department& department);
        Department( Department&& department);
        Department& operator=(Department&& department);
        ErrorCode addEmployee(const Employee* employee);
        ErrorCode removeEmployee(int id);
        friend std::ostream& operator<<(std::ostream& os, const Department& department);
        bool operator>(const Department& other) const;
        bool operator<(const Department& other) const;
        bool operator==(const Department& other) const;
        const Employee& operator[](int index) const;
        Employee& operator[](int index);
        Department& operator()(int percentage);
        explicit operator bool() const;
};

