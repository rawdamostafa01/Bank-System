#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "Person.h"
#include "Client.h"
#include "Validation.h"
#include "FilesHelper.h"
using namespace std;

class ClientManager
{

    

public:

    template<typename T>
    static T ask(const string& prompt) {
        T value;
        cout << prompt;
        while (!(cin >> value)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input, try again: ";
        }
        return value;
    }


    static void printClientMenu() {
        system("cls");
        cout << "\n==============================\n";
        cout << "        Client Menu\n";
        cout << "==============================\n"
            << "1. Check balance\n"
            << "2. Deposit\n"
            << "3. Withdraw\n"
            << "4. Transfer\n"
            << "5. Display my info\n"
            << "6. Update password\n"
            << "7. Logout\n"
            << "Choice: ";
    }
   

      static void updatePassword(Person* person) {
        if (!person) return;

        if (!Validation::verifyPassword(person->getPassword())) {
            cout << "Wrong password.\n";
            return;
        }

        string newPass;
        cout << "Enter new password: ";
        cin >> newPass;
        try {
            person->setPassword(newPass);
        }
        catch (const invalid_argument& ex) {
            cout << ex.what() << "\n"; return; }

        
        if (dynamic_cast<Admin*>(person))         FilesHelper::saveAllAdmins();
        else if (dynamic_cast<Employee*>(person)) FilesHelper::saveAllEmployees();
        else if (dynamic_cast<Client*>(person))   FilesHelper::saveAllClients();

        cout << "Password updated.\n";
    }

    static Client* login(int id, string password) {
        for (auto& c : FilesHelper::allClients)
            if (c.getId() == id && c.getPassword() == password)
                return &c;
        return nullptr;
    }

    static bool clientOptions(Client* client) {
        printClientMenu();
        int choice = ask<int>("");

        if (choice == 7) {
            cout << "Logged out.\n";
            return false;
        }

        cout << "\n------------------------------\n";

        try {
            switch (choice) {
            case 1:
                client->checkBalance();
                break;

            case 2:
                client->deposit(ask<double>("Amount: "));
                FilesHelper::saveAllClients();
                cout << "Balance now: " << client->getBalance() << "\n";
                break;

            case 3:
                client->withdraw(ask<double>("Amount: "));
                FilesHelper::saveAllClients();
                cout << "Balance now: " << client->getBalance() << "\n";
                break;

            case 4: {
                int rid = ask<int>("Client id: ");

                Client* recipient = nullptr;
                for (auto& c : FilesHelper::allClients)
                    if (c.getId() == rid) { recipient = &c; break; }

                if (!recipient) { cout << "Client not found.\n"; break; }
                if (recipient == client) { cout << "Cannot transfer to yourself.\n"; break; }

                client->transferTo(ask<double>("Amount: "), *recipient);
                FilesHelper::saveAllClients();
                cout << "Balance now: " << client->getBalance() << "\n";
                break;
            }

            case 5:
                cout << "My info:\n";
                cout << client->display();
                break;

            case 6:
                updatePassword(client);
                FilesHelper::saveAllClients();
                break;

            default:
                cout << "Invalid choice.\n";
            }
        }
        catch (const exception& ex) {
            cout << ex.what() << endl;
        }

        cout << "------------------------------\n";
        cout << "Press Enter to continue...";
        cin.ignore(1000, '\n');
        cin.get();
        return true;
    }
};
