#pragma once
#include <fstream>
#include <string>
#include <vector>
#include <exception> 
#include "Parser.h"
using namespace std;

class FilesHelper
{
public:

	inline static vector<Client>   allClients;
	inline static vector<Employee> allEmployees;
	inline static vector<Admin>    allAdmins;

	
	static void saveLastId(const string& fileName, int id) {

		ofstream file(fileName, ios::out); 

		if (!file) throw runtime_error("Cannot open " + fileName);

		file << id; 
		file.close();
	}

	static int getLastId(const string& fileName) {

		ifstream file(fileName);
		int id = 0;  
		if (file) file >> id;
		return id;
	}

	static void saveClient(Client& c) {

		int lastId = getLastId("lastClientId.txt")+1;
		
		ofstream file("clients.txt", ios::app);
		if (!file) throw runtime_error("Cannot open clients.txt");

		file << c.getName() << "&" << c.getPassword() << "&"
			<< lastId << "&" << c.getBalance() << "\n";
		file.close();

		saveLastId("lastClientId.txt", lastId);
		c.setId(lastId);
	}

	//works for both Employee and Admin
	static void saveEmployee(const string& fileName,const string& lastIdFile,Employee& e) {

		int lastId = getLastId(lastIdFile)+1;

		ofstream file(fileName, ios::app);
		if (!file) throw runtime_error("Cannot open " + fileName);

		file << e.getName() << "&" << e.getPassword() << "&"
			<< lastId<< "&" << e.getSalary() << "\n";
		file.close();

		saveLastId(lastIdFile, lastId);
		e.setId(lastId);
	}

	static void getClients() {
		allClients.clear();                
		ifstream file("clients.txt");
		string line;
		while (getline(file, line)) {
			if (line.empty()) continue;     
			allClients.push_back(Parser::parseToClient(line));
		}
	}

	static void getEmployees() {
		allEmployees.clear();
		ifstream file("employees.txt");
		string line;
		while (getline(file, line)) {
			if (line.empty()) continue;
			allEmployees.push_back(Parser::parseToEmployee(line));
		}
	}

	static void getAdmins() {
		allAdmins.clear();
		ifstream file("admins.txt");
		string line;
		while (getline(file, line)) {
			if (line.empty()) continue;
			allAdmins.push_back(Parser::parseToAdmin(line));
		}
	}

	static void clearFile(const string& fileName, const string& lastIdFile) {

		ofstream file(fileName, ios::out);
		if (!file) throw runtime_error("Cannot open " + fileName);
		file.close();

		saveLastId(lastIdFile, 0);
	}

	static void saveAllClients() {
		ofstream file("clients.txt", ios::out);
		if (!file) throw runtime_error("Cannot open clients.txt");
		for (const auto& c : allClients)
			file << c.getName() << "&" << c.getPassword() << "&"
			<< c.getId() << "&" << c.getBalance() << "\n";
	}

	static void saveAllEmployees() {
		ofstream file("employees.txt", ios::out);
		if (!file) throw runtime_error("Cannot open employees.txt");
		for (const auto& e : allEmployees)
			file << e.getName() << "&" << e.getPassword() << "&"
			<< e.getId() << "&" << e.getSalary() << "\n";
	}

	static void saveAllAdmins() {
		ofstream file("admins.txt", ios::out);
		if (!file) throw runtime_error("Cannot open admins.txt");
		for (const auto& e : allAdmins)
			file << e.getName() << "&" << e.getPassword() << "&"
			<< e.getId() << "&" << e.getSalary() << "\n";
	}
};

