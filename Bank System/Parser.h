#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
using namespace std;
class Parser
{
private:

	template<typename T>
	static T parseTo(const string& line) {
		vector<string> p = split(line);
		if (p.size() != 4)
			throw runtime_error("Invalid data line: " + line);
		      //T(name,pass,id,salary/balanc)
		return T(p[0], p[1], stoi(p[2]), stod(p[3]));
	}

	static vector<string> split(const string& line) {
		vector<string>parts;
		string part;
		stringstream ss(line);
		while (getline(ss, part, '&')) {
			parts.push_back(part);
		}
			return parts;
	}
public:
	

	static Client parseToClient(const string& line) { return parseTo<Client>(line);}
	static Employee parseToEmployee(const string& line) { return parseTo<Employee>(line); }
	static Admin parseToAdmin(const string& line) { return parseTo<Admin>(line); }
};

