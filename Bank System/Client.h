#pragma once
#include "Person.h"
class Client :
    public Person
{
private:
    double balance;

public:
    Client(const string& name, const string& password, int id,double balance)
        :Person(name,password,id){
        setBalance(balance);
    }

    Client(const string& name, const string& password, double balance)
        : Client(name, password, 0, balance) {
    }
    //setter
    void setBalance(double balance) {
        if (!Validation::validBalance(balance)) {
            throw invalid_argument("\nBalanc must be at least 1500 ");
            
      }
        this->balance = balance;
    }
    //getter
    double getBalance()const {

        return balance;
    }

    //method
    void deposit(double amount){
       if (amount > 0) {
        balance += amount;
       }
       else
       {
           cout << "Invalid amount\n";
       }
    }

    void withdraw(double amount) {
       if (amount > 0 && balance - amount >= 1500) {
        balance -= amount;
       }
       else
       {
           cout << "Cannot withdraw\n";
       }
    }

    void transferTo(double amount, Client& recipient) {
       if (amount > 0 && balance - amount >= 1500) {
        balance -= amount;
        recipient.balance += amount;
       }
       else
       {
           cout << "Cannot transfer\n";
       }
    }

    void checkBalance() const {
    cout << "Balance: " << balance << "\n\n";
    }

    //getinfo
     string display() const override {
        return (
             Person::display()+
            "Balance: "+ Validation::to_string_delax(balance) + "\n\n"
            );
     }
};

