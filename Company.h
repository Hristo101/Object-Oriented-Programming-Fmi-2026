#pragma once
#include "Department.h"
class Company
{
   private:
	   Company();
	   Department departments[10];
	   unsigned countOfDepartments;
	   Department* searchDepartmentByName(const char* name,int& index);
   public:
	   static Company& getInstance();
	   Company(const Company& other) = delete;
	   Company(Company&& other) = delete;
	   Company& operator=(const Company& other) = delete;
	   Company& operator=(Company&& other) = delete;
	   ErrorCode addDepartment(const char* name);
	   ErrorCode removeDepartment(const char* name);
	   ErrorCode addEmployeeToDepartment(const char* departmentName, const Employee& employee);
	   ErrorCode removeEmployeeFromDepartment(const char* departmentName, unsigned id);
	   friend std::ostream& operator<<(std::ostream& os, Company& company);
	   explicit operator bool() const;
	   const Department* operator[](const char* name) const;
	   Department* operator[](const char* name);
};

