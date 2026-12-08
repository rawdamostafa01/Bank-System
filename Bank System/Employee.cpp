#include "Employee.h"
#include "FileManager.h"
#include <iostream>

void Employee::addClient(Client& client) {
    FileManager fm;
    fm.addClient(client);   
}

Client* Employee::searchClient(int id) {
    for (auto& c : FilesHelper::allClients)
        if (c.getId() == id) return &c;
    return nullptr;
}

void Employee::listClient() {
    for (const auto& c : FilesHelper::allClients)
        cout << c.display() << "-----------------\n";
}

void Employee::editClient(int id, string name, string password, double balance) {
    Client* c = searchClient(id);
    if (!c) { cout << "Client not found.\n"; return; }

    Client updated(name, password, id, balance);
    *c = updated;
    FilesHelper::saveAllClients();
}
