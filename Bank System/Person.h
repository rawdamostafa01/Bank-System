#pragma once
#include <iostream>
#include <string>
#include<stdexcept>
#include<vector>
#include "Validation.h"

using namespace std;

class Person
{
	/*attributes*/
protected:
	string name, password;
	int id;

public:

	Person(const string& name, const string& password,  int id=0): id(id) {
		setName(name);
		setPassword(password);

	}


	/*setters */
	void setName(const string& name) {

		if (!Validation::validName(name))
			throw invalid_argument("name must be alphabetic chars and min size 3 and max size 20. ");
		this->name = name;

	}
	void setId(int id) {
		this->id = id;
	}
	void setPassword(const string& Password)
	{
		if (!Validation::validPassword(Password))
			throw invalid_argument("\n Password must be with min size 8 and max size 20 without spaces.\n ");
		this->password = Password;
	}
	
	/*getters*/
	const string& getName()const { return name; }

	 int getId()const { return id; }
	
	const string& getPassword() const { return password; }

	
	/*get info*/
	virtual string display() const {
		return (
			"Name:" + name
			+ "\nId: " + to_string(id)+"\n"

			);

		

	}

};



