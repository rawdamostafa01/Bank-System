#pragma once
#include <iostream>
#include <string>
#include "Person.h"
#include "Client.h"
#include "Employee.h"
#include "FilesHelper.h"
#include "FileManager.h"
#include "ClientManager.h"
using namespace std;

class EmployeeManager
{
public:
    static void printEmployeeMenu()
    {
        cout << "\n==============================\n";
        cout << "        EMPLOYEE MENU\n";
        cout << "==============================\n";
        cout << " 1. New client\n";
        cout << " 2. List all clients\n";
        cout << " 3. Search for client\n";
        cout << " 4. Edit client info\n";
        cout << " 5. Display my info\n";
        cout << " 6. Update password\n";
        cout << " 7. Logout\n";
        cout << "==============================\n";
        cout << "Your choice: ";
    }

    static void newClient(Employee* employee)
    {
        if (employee == nullptr)
            return;

        string name, password;
        double balance;

        cout << "Enter client name: ";
        cin >> name;

        cout << "Enter client password: ";
        cin >> password;

        cout << "Enter client balance: ";
        cin >> balance;

        try
        {
            Client client(name, password, balance);
            employee->addClient(client);

            cout << "Client added successfully!\n";
            cout << "Client ID: " << client.getId() << "\n";
        }
        catch (const exception& e)
        {
            cout << e.what() << "\n";
        }
    }

    static void listAllClients(Employee* employee)
    {
        if (employee == nullptr)
            return;

        try
        {
            FileManager fm;
            fm.getAllClients();

            if (FilesHelper::allClients.empty())
            {
                cout << "No clients found.\n";
                return;
            }

            employee->listClient();
        }
        catch (const exception& e)
        {
            cout << e.what() << "\n";
        }
    }

    static void searchForClient(Employee* employee)
    {
        if (employee == nullptr)
            return;

        int id;

        cout << "Enter client ID: ";
        cin >> id;

        try
        {
            FileManager fm;
            fm.getAllClients();

            Client* client = employee->searchClient(id);

            if (client != nullptr)
                cout << client->display();
            else
                cout << "Client not found.\n";
        }
        catch (const exception& e)
        {
            cout << e.what() << "\n";
        }
    }

    static void editClientInfo(Employee* employee)
    {
        if (employee == nullptr)
            return;

        int id;
        string name, password;
        double balance;

        cout << "Enter client ID to edit: ";
        cin >> id;

        try
        {
            FileManager fm;
            fm.getAllClients();

            Client* client = employee->searchClient(id);

            if (client == nullptr)
            {
                cout << "Client not found.\n";
                return;
            }

            cout << "Enter new client name: ";
            cin >> name;

            cout << "Enter new client password: ";
            cin >> password;

            cout << "Enter new client balance: ";
            cin >> balance;

            employee->editClient(id, name, password, balance);

            cout << "Client information updated successfully.\n";
        }
        catch (const exception& e)
        {
            cout << e.what() << "\n";
        }
    }

    static Employee* login(int id, string password)
    {
        for (size_t i = 0; i < FilesHelper::allEmployees.size(); i++)
        {
            if (FilesHelper::allEmployees[i].getId() == id and FilesHelper::allEmployees[i].getPassword() == password)
                return &FilesHelper::allEmployees[i];
        }
        return nullptr;
    }

    static bool employeeOptions(Employee* employee)
    {
        if (employee == nullptr)
            return false;

        system("cls");
        printEmployeeMenu();

        int choice;
        cin >> choice;

        if (choice == 7)
            return false;

        system("cls");

        switch (choice)
        {
        case 1:
            cout << "===== NEW CLIENT =====\n";
            newClient(employee);
            break;

        case 2:
            cout << "===== ALL CLIENTS =====\n";
            listAllClients(employee);
            break;

        case 3:
            cout << "===== SEARCH CLIENT =====\n";
            searchForClient(employee);
            break;

        case 4:
            cout << "===== EDIT CLIENT =====\n";
            editClientInfo(employee);
            break;

        case 5:
            cout << "===== MY INFO =====\n";
            cout << employee->display();
            break;

        case 6:
            cout << "===== UPDATE PASSWORD =====\n";
            ClientManager::updatePassword(employee);
            FilesHelper::saveAllEmployees();
            break;

        default:
            cout << "Invalid choice.\n";
        }

        cout << "\nPress Enter to go back...";
        cin.ignore();
        cin.get();
        return true;
    }
};

