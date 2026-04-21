#include "Company.h"

 Department* Company::searchDepartmentByName(const char* name,int& index)
{
	for (int i = 0; i < countOfDepartments; i++)
	{
		if (strcmp(departments[i].getDepartmentName(),name) == 0)
		{
			index = i;
			return &departments[i];
		}
	}

	return nullptr;
}

 Company& Company::getInstance()
 {
	static Company company;
	 return company;
 }

ErrorCode Company::addDepartment(const char* name)
{
	if (name == nullptr)
	{
		return ErrorCode::InvalidInput;
	}
	int index = 0;
	Department* dept = this->searchDepartmentByName(name,index);

	if (dept != nullptr)
	{
		return ErrorCode::Duplicate;
	}

	if (countOfDepartments == 10)
	{
		return ErrorCode::Full;
	}

	Department depart(name,8);

	departments[countOfDepartments++] = depart;

	return ErrorCode::OK;
}

ErrorCode Company::removeDepartment(const char* name)
{
	if (name == nullptr)
	{
		return ErrorCode::InvalidInput;
	}
	int index = 0;
	Department* dept = this->searchDepartmentByName(name,index);

	if (dept == nullptr)
	{
		return ErrorCode::NotFound;
	}

	for (int i = index; i < countOfDepartments; i++)
	{
		Department temp = departments[i];
		departments[i] = departments[i + 1];
		departments[i + 1] = temp;
	}

	countOfDepartments--;

	return ErrorCode::OK;
}

ErrorCode Company::addEmployeeToDepartment(const char* departmentName, const Employee& employee)
{
	if (departmentName == nullptr)
	{
		return ErrorCode::InvalidInput;
	}
	int index = 0;
	Department* dept = this->searchDepartmentByName(departmentName, index);


	if (dept == nullptr)
	{
		return ErrorCode::NotFound;
	}

	return dept->addEmployee(&employee);
}

ErrorCode Company::removeEmployeeFromDepartment(const char* departmentName, unsigned id)
{
	if (departmentName == nullptr)
	{
		return ErrorCode::InvalidInput;
	}

	if (id < 0)
	{
		return ErrorCode::InvalidInput;
	}

	int index = 0;
	Department* dept = this->searchDepartmentByName(departmentName, index);


	if (dept == nullptr)
	{
		return ErrorCode::NotFound;
	}

	return dept->removeEmployee(id);
}

std::ostream& operator<<(std::ostream& os, Company& company)
{
	for (int i = 0; i < company.countOfDepartments; i++)
	{
		os << company.departments[i];
	}
	return os;
}
Company::operator bool() const{

	for (int i = 0; i < countOfDepartments; i++)
	{
		if (departments[i])
		{
			return true;
		}
	}
	return false;
}
Company::Company()
{
	this->countOfDepartments = 0;
}

const Department* Company::operator[](const char* name) const
{
	if (name == nullptr)
	{
		return nullptr;
	}

	const Department* department = nullptr;

	for (int i = 0; i < countOfDepartments; i++)
	{
		if (strcmp(departments[i].getDepartmentName(), name) == 0)
		{
			department = &(departments[i]);
		}
	}

	if (department == nullptr)
	{
		return nullptr;
	}

	return department;
}

Department* Company::operator[](const char* name)
{
	if (name == nullptr)
	{
		return nullptr;
	}
	int index = 0;

	Department* dept = this->searchDepartmentByName(name,index);

	if (dept == nullptr)
	{
		return nullptr;
	}

	return dept;
}
