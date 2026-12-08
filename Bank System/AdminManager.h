#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "Admin.h"
#include "FileManager.h"
#include "ClientManager.h"
using namespace std;

class AdminManager {


public:
    static void printAdminMenu() {
        system("cls");
        cout << "\n==============================\n";
        cout << "        Admin Menu\n";
        cout << "==============================\n"
            << "1.  Display my info\n"
            << "2.  Update password\n"
            << "3.  Add new client\n"
            << "4.  List all clients\n"
            << "5.  Search for client\n"
            << "6.  Edit client info\n"
            << "7.  Add new employee\n"
            << "8.  List all employees\n"
            << "9.  Search for employee\n"
            << "10. Edit employee info\n"
            << "11. Logout\n";
    }

    static Admin* login(int id, string password) {
        FileManager fm;
        fm.getAllAdmins();
        for (auto& a : FilesHelper::allAdmins)
            if (a.getId() == id && a.getPassword() == password)
                return &a;
        return nullptr;
    }

    static bool AdminOptions(Admin* admin) {
        FileManager fm;
        fm.getAllEmployees();
        fm.getAllClients();

        printAdminMenu();
        int choice = ClientManager::ask<int>("Your choice: ");

        if (choice == 11) {
            cout << "Logged out.\n";
            return false;
        }

        cout << "\n------------------------------\n";

        switch (choice) {
        case 1:
            cout << admin->display();
            break;
        case 2:
            ClientManager::updatePassword(admin);
            FilesHelper::saveAllAdmins();
            break;

            // ----client -----
        case 3: {
            string name = ClientManager::ask<string>("Name: ");
            string pass = ClientManager::ask<string>("Password: ");
            double balance = ClientManager::ask<double>("Balance: ");
            try {
                Client c(name, pass, balance);
                admin->addClient(c);
                cout << "Client added with ID " << c.getId() << "\n";
            }
            catch (const invalid_argument& ex) { cout << ex.what() << "\n"; }
            break;
        }
        case 4:
            admin->listClient();
            break;
        case 5: {
            int id = ClientManager::ask<int>("Client ID: ");
            Client* c = admin->searchClient(id);
            if (c) cout << c->display();
            else   cout << "Client not found.\n";
            break;
        }
        case 6: {
            int id = ClientManager::ask<int>("Client ID: ");
            string name = ClientManager::ask<string>("New name: ");
            string pass = ClientManager::ask<string>("New password: ");
            double balance = ClientManager::ask<double>("New balance: ");
            try { admin->editClient(id, name, pass, balance); }
            catch (const invalid_argument& ex) { cout << ex.what() << "\n"; }
            break;
        }

            //-----employees------
        case 7: {
            string name = ClientManager::ask<string>("Name: ");
            string pass = ClientManager::ask<string>("Password: ");
            double salary = ClientManager::ask<double>("Salary: ");
            try {
                Employee e(name, pass, salary);
                admin->addEmployee(e);
                cout << "Employee added with ID " << e.getId() << "\n";
            }
            catch (const invalid_argument& ex) { cout << ex.what() << "\n"; }
            break;
        }
        case 8:
            admin->listEmployee();
            break;
        case 9: {
            int id = ClientManager::ask<int>("Employee ID: ");
            Employee* e = admin->searchEmployee(id);
            if (e) cout << e->display();
            else   cout << "Employee not found.\n";
            break;
        }
        case 10: {
            int id = ClientManager::ask<int>("Employee ID: ");
            string name = ClientManager::ask<string>("New name: ");
            string pass = ClientManager::ask<string>("New password: ");
            double salary = ClientManager::ask<double>("New salary: ");
            try { admin->editEmployee(id, name, pass, salary); }
            catch (const invalid_argument& ex) { cout << ex.what() << "\n"; }
            break;
        }
        default:
            cout << "Invalid choice.\n";
        }

        cout << "------------------------------\n";
        cout << "Press Enter to continue...";
        cin.ignore(1000, '\n');
        cin.get();
        return true;
    }
};

