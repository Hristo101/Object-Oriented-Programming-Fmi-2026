#pragma once
#include <iostream>
#include "ErrorCode.h"
class Employee
{
  private:
      unsigned int id;
      char name[128];
      char position[128];
      double salary;
      static unsigned idCounter;
   public:
      Employee();
      Employee(const char* name,const char* position,double salary);
       ErrorCode setName(const char* name);
       ErrorCode setPosition(const char* name);
       ErrorCode setSalary(double salary);

       const char* getName() const;
       const char* getPosition() const;
       int getId() const;
       double getSalary() const;
       ErrorCode updateSalary(double amount);
       static int getLastId();
       friend std::ostream& operator<<(std::ostream& os,const Employee& employee);
       bool operator>(const Employee& other) const;
       bool operator<(const Employee& other) const;
       bool operator==(const Employee& other) const;
       Employee& operator++();
       Employee operator++(int dummy);

};
