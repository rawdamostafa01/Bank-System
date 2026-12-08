#include "Admin.h"
#include "FileManager.h"
#include <iostream>

void Admin::addEmployee(Employee& employee) {
    FileManager fm;
    fm.addEmployee(employee);
}

Employee* Admin::searchEmployee(int id) {
    for (auto& e : FilesHelper::allEmployees)
        if (e.getId() == id) return &e;
    return nullptr;
}

void Admin::listEmployee() {
    for (const auto& e : FilesHelper::allEmployees)
        cout << e.display() << "-----------------\n";
}

void Admin::editEmployee(int id, string name, string password, double salary) {
    Employee* e = searchEmployee(id);
    if (!e) { cout << "Employee not found.\n"; return; }

    Employee updated(name, password, id, salary);
    *e = updated;
    FilesHelper::saveAllEmployees();
}
