#pragma once
#include "Person.h"
#include"Client.h"
class Employee :
    public Person
{
protected:
    double salary;
public:
    Employee(const string& name, const string& password, int id, double salary)
        :Person(name, password, id) {
        setSalary(salary);
    }
    Employee(const string& name, const string& password, double salary)
        : Employee(name, password, 0, salary) {
    }
    //settter
    void setSalary(double salary) {
        if (!Validation::validSalary(salary)) {
            throw invalid_argument("\nSalary must be at least 5000");
        }
        this->salary = salary;
    }
    //getter
    double getSalary()const {
        return salary;
    }
    //getinfo
    string display() const override {
        return (
            Person::display() +
            "Salary: " + Validation::to_string_delax(salary) + "\n\n");

    }

    void addClient(Client& client);
    Client* searchClient(int id);
    void listClient();
    void editClient(int id, string name, string password, double balance);
};