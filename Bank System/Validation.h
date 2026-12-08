#pragma once
#include <iostream>
#include <string>

using namespace std;

class Validation {
public:


    static bool validName(const string& name) {
        if (name.size() < 3 or name.size() > 20)
        {
            return false;
        }
        for (int i = 0;i < name.size();i++) {

            if (!isalpha(name[i])) {


                return false;
            }
        }

        return true;
    }

    static bool validPassword(const string& password) {
        if (password.size() < 8 or password.size() > 20)
            return false;

        for (char c : password)
            if (c == ' ' or c == '&')
                return false;

        return true;
    }

    static bool validBalance(double balance) {
        return balance >= 1500;
    }

    static bool validSalary(double salary) {
        return salary >= 5000;
    }

    // returns true if the entered password matches the stored one
    static bool verifyPassword(const string& stored) {
        string input;
        cout << "Enter your current password: ";
        cin >> input;
        cout << "\n";
        return input == stored;
    }

    static string to_string_delax(double x) {
        x = (int)(x * 100 + 0.5) / 100.0;
        string s = to_string(x);
        s = s.substr(0, s.find('.') + 3);

        while (s.back() == '0') s.pop_back();
        if (s.back() == '.') s.pop_back();
        return s;
    }
   


};



