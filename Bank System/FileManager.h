#pragma once
#include <iostream>
#include <stdexcept>
#include "DataSourceInterface.h"
#include "FilesHelper.h"

class FileManager : public DataSourceInterface
{
public:
    void addClient(Client& obj) override {
        FilesHelper::saveClient(obj);               
        FilesHelper::allClients.push_back(obj);
    }
    void addEmployee(Employee& obj) override {
        FilesHelper::saveEmployee("employees.txt", "lastEmployeeId.txt", obj);
        FilesHelper::allEmployees.push_back(obj);
    }
    void addAdmin(Admin& obj) override {
        FilesHelper::saveEmployee("admins.txt", "lastAdminId.txt", obj);
        FilesHelper::allAdmins.push_back(obj);
    }

    void getAllClients() override { FilesHelper::getClients(); }
    void getAllEmployees() override { FilesHelper::getEmployees(); }
    void getAllAdmins() override { FilesHelper::getAdmins(); }

    void removeAllClients() override {
        FilesHelper::clearFile("clients.txt", "lastClientId.txt");
        FilesHelper::allClients.clear();
    }
    void removeAllEmployees() override {
        FilesHelper::clearFile("employees.txt", "lastEmployeeId.txt");
        FilesHelper::allEmployees.clear();
    }
    void removeAllAdmins() override {
        FilesHelper::clearFile("admins.txt", "lastAdminId.txt");
        FilesHelper::allAdmins.clear();
    }
};

