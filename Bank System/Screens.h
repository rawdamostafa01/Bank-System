#pragma once
#define NOMINMAX
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <algorithm>
#ifdef _WIN32
#include <windows.h>
#endif
#include "FilesHelper.h"
#include "ClientManager.h"
 #include "EmployeeManager.h"   
#include "AdminManager.h"
using namespace std;

class Screens {
private:
    static void sleepMs(int ms) {
        this_thread::sleep_for(chrono::milliseconds(ms));
    }

    static void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    static int readInt() {
        int x;
        while (!(cin >> x)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << margin(24) << "Please enter a number: ";
        }
        return x;
    }

    static void waitEnter() {
        cout << "\n" << margin(30) << "Press Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

    static int consoleWidth() {
#ifdef _WIN32
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))
            return csbi.srWindow.Right - csbi.srWindow.Left + 1;
#endif
        return 80;
    }

    static string margin(int blockWidth) {
        int pad = (consoleWidth() - blockWidth) / 2;
        return string(pad > 0 ? pad : 0, ' ');
    }

    static void printCentered(const string& text) {
        cout << margin((int)text.size()) << text << "\n";
    }

    static void typeCentered(const string& text, int delay = 30) {
        cout << margin((int)text.size());
        for (char ch : text) { cout << ch << flush; sleepMs(delay); }
        cout << "\n";
    }

    static string spaced(const string& s, int gap = 2) {
        string r;
        for (size_t i = 0; i < s.size(); i++) {
            r += s[i];
            if (i + 1 < s.size()) r += string(gap, ' ');
        }
        return r;
    }

    static void printBoxed(const vector<string>& lines, char border = '*', int width = 46, bool animate = false) {
        string m = margin(width);
        string edge(width, border);
        cout << m << edge << "\n";
        if (animate) sleepMs(120);
        for (const string& l : lines) {
            int space = width - 2 - (int)l.size();
            int left = space > 0 ? space / 2 : 0;
            int right = space > 0 ? space - left : 0;
            cout << m << border << string(left, ' ') << l << string(right, ' ') << border << "\n" << flush;
            if (animate) sleepMs(120);
        }
        cout << m << edge << "\n";
    }

    static void spinner(const string& label, int rounds = 14) {
        const char frames[] = { '|', '/', '-', '\\' };
        string m = margin((int)label.size() + 8);
        for (int i = 0; i < rounds; i++) {
            cout << "\r" << m << label << " " << frames[i % 4] << flush;
            sleepMs(100);
        }
        cout << "\r" << m << label << " ... OK  \n";
    }

    static void loadingBar(const string& label) {
        printCentered(label);
        cout << margin(40) << "[";
        for (int i = 0; i < 38; i++) { cout << "=" << flush; sleepMs(35); }
        cout << "]\n";
    }

public:
    static void bankName() {
        cout << "\n";
        printBoxed({
            "",
            spaced("B A N K", 2),
            "",
            "Safe  -  Fast  -  Trusted",
            ""
            }, '*', 46);
        cout << "\n";
    }

    static void welcome() {
        cout << "\n";
        printBoxed({
            "",
            spaced("WELCOME", 3),
            "to your digital bank",
            ""
            }, '=', 46, true);
        cout << "\n";
        typeCentered("Your money. Your control. Anytime.", 35);
        cout << "\n";
        spinner("Connecting to secure server");
        loadingBar("Loading your data");
        sleepMs(400);
    }

    static void loginOptions() {
        string m = margin(26);
        cout << m <<"+-------------------------+ \n"
            << m << "|        LOGIN AS         |\n"
            << m << "+-------------------------+\n"
            << m << "|  [1]  Client            |\n"
            << m << "|  [2]  Employee          |\n"
            << m << "|  [3]  Admin             |\n"
            << m << "|  [4]  Exit              |\n"
            << m << "+-------------------------+\n\n"
            << m << " Your choice > ";
    }

   
    static int loginAs() {
        loginOptions();
        int c = readInt();
        if (c < 1 || c > 4) {
            invalid(c);
            return 0;
        }
        return c;
    }

    static void invalid(int c) {
        cout << "\n";
        printCentered("[!] " + to_string(c) + " is not a valid choice.");
        printCentered("Please pick a number from 1 to 4.");
    }

    static void logout() {
        cout << "\n" << margin(24);
        string s = "Logging out safely";
        for (char ch : s) { cout << ch << flush; sleepMs(30); }
        for (int i = 0; i < 3; i++) { cout << "." << flush; sleepMs(300); }
        cout << "\n";
        typeCentered("Thank you for banking with us. Goodbye!", 25);
        cout << "\n";
    }

    static void loginScreen(int c) {
        string m = margin(26);
        cout << "\n";
        printCentered("-------- LOGIN --------");
        cout << m << "ID       : ";
        int id = readInt();
        cout << m << "Password : ";
        string password;
        cin >> password;

        switch (c) {
        case 1: {
            Client* client = ClientManager::login(id, password);
            if (!client) {
                cout << "\n";
                printCentered("[!] Wrong id or password.");
                return;
            }
            cout << "\n";
            typeCentered("Welcome back, " + client->getName() + "!", 35);
            while (ClientManager::clientOptions(client)) {}
            logout();
            break;
        }
        case 2: {
             Employee* employee = EmployeeManager::login(id, password);
             if (!employee) {
                 cout << "\n";
             printCentered("[!] Wrong id or password.");
             return; 
             }
             cout << "\n";

             typeCentered("Welcome back, " + employee->getName() + "!", 35);
             while (EmployeeManager::employeeOptions(employee)) {}
             logout();
           
            break;
        }
        case 3: {
            Admin* admin = AdminManager::login(id, password);
            if (!admin) {
                cout << "\n";
                printCentered("[!] Wrong id or password.");
                return;
            }
            cout << "\n";
            typeCentered("Welcome back, " + admin->getName() + "!", 35);
            while (AdminManager::AdminOptions(admin)) {}
            logout();
            break;
        }
        }
    }

    static void runApp() {
        FilesHelper::getClients();
        FilesHelper::getEmployees();
        FilesHelper::getAdmins();

        clearScreen();
        welcome();                 
        bool first = true;

        while (true) {
            if (!first) {           
                clearScreen();
                bankName();
            }
            first = false;

            int c = loginAs();
            if (c == 4) {
                logout();
                break;
            }
            if (c == 0) {
                waitEnter();
                continue;
            }
            loginScreen(c);
            waitEnter();
        }
    }
};