#pragma once
#include <iostream>
#include <string>
#include "Employee.h"
using namespace std;
class Admin : public Employee
{
public:

	Admin(const string& name, const string& password, int id, double salary)
		: Employee(name, password, id, salary) {
	}

	Admin(const string& name, const string& password, double salary)
		: Admin(name, password, 0, salary) {
	}

	void addEmployee(Employee& employee);
	Employee* searchEmployee(int id);
	void editEmployee(int id, string name, string password, double salary);
	void listEmployee();
};
