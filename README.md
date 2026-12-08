# Bank System

A console-based banking system written in C++. Clients, bank employees and administrators each log in with their own ID and password and get a menu of the actions their role allows. All accounts are stored in plain text files, so the data is still there the next time the program runs.

## Features

*Client*

- Log in with ID and password
- Check balance
- Deposit and withdraw (a minimum balance of 1500 is always kept)
- Transfer money to another client by ID
- Display own account details
- Change password

*Employee*

- Log in with ID and password
- Add a new client (name, password, starting balance)
- List all clients
- Search for a client by ID
- Edit a client's name, password and balance
- Display own details, change password

*Admin* (everything an employee can do, plus)

- Add a new employee
- List all employees
- Search for an employee by ID
- Edit an employee's name, password and salary
- Display own details, change password

Input is validated before it is accepted: names must be 3 to 20 alphabetic characters, passwords 8 to 20 characters with no spaces, balances at least 1500 and salaries at least 5000. A rejected value produces a message instead of crashing the program.

## Demo accounts

The repository ships with sample data so the program runs straight after a clone. All of these accounts are fake.

| Role     | ID | Password    |
| -------- | -- | ----------- |
| Client   | 1  | 12345678910 |
| Client   | 2  | pass5678    |
| Client   | 3  | 1234567899  |
| Employee | 1  | 111111111   |
| Employee | 2  | 12345678910 |
| Admin    | 1  | 123456789   |

## Build and run

### Visual Studio (Windows)

1. Open Bank System.slnx in Visual Studio 2026.
2. Pick the x64 platform and build the solution (Ctrl+Shift+B).
3. Run with Ctrl+F5.

The program reads and writes its .txt files relative to the working directory, which Visual Studio sets to the project folder by default, so the data files are found without any setup.

### g++ / MinGW

bash
g++ -std=c++17 *.cpp -o bank
./bank


On g++ you also need to add #include <limits> to ClientManager.h, because that header uses numeric_limits and MSVC only finds it through another include.

## Project structure


Bank System.slnx              Visual Studio solution
Bank System/
  main.cpp                    Entry point: sets the console colour, starts the app
  Screens.h                   Console UI: banners, centred layout, spinner, loading bar
  Person.h                    Base class: name, password, id, validation on set
  Client.h                    Client: balance, deposit, withdraw, transfer
  Employee.h / Employee.cpp   Employee: salary, add / search / list / edit clients
  Admin.h / Admin.cpp         Admin: inherits Employee, adds employee management
  ClientManager.h             Client login and client menu loop
  EmployeeManager.h           Employee login and employee menu loop
  AdminManager.h              Admin login and admin menu loop
  Validation.h                Name, password, balance and salary rules
  Parser.h                    Turns a stored line into a Client / Employee / Admin
  FilesHelper.h               In-memory account lists and all file reading/writing
  FileManager.h               File-backed implementation of DataSourceInterface
  DataSourceInterface.h       Abstract interface for the data source
  clients.txt                 Client records
  employees.txt               Employee records
  admins.txt                  Admin records
  lastClientId.txt            Last used client ID
  lastEmployeeId.txt          Last used employee ID
  lastAdminId.txt             Last used admin ID


## How data is stored

Each account is one line in its file, with fields separated by &:


name&password&id&balance      clients.txt
name&password&id&salary       employees.txt
name&password&id&salary       admins.txt


The lastXId.txt files hold the last ID that was handed out, so new accounts always get a fresh one. Adding an account appends a line; editing rewrites the whole file.

## Design notes
- *Inheritance and polymorphism.* Person is the base class. Client and Employee derive from it, and Admin derives from Employee. display() is virtual and each class builds its own version on top of the base one.
- *Interface plus implementation.* DataSourceInterface declares the add / get / remove operations for every account type, and FileManager implements them against the text files. A different storage backend could be dropped in behind the same interface.
- *Templates.* Parser::parseTo<T>() builds any record type from a stored line, and ClientManager::ask<T>() reads and re-prompts until the input parses as the requested type.
- *Exceptions.* Constructors and setters throw invalid_argument when a value breaks a rule, and the menus catch it and print the message.

## Known limitations

- Passwords are stored and compared in plain text. This is a learning project, not a real banking backend; hashing and proper authentication are out of scope.
- Money is held in a double, so very large balances or many operations would drift. A production system would store integer cents.
- Single user, console only, no database, no tests.
- Windows-first: the console colour, system("cls") and the window-width call are Windows specific, with a clear fallback on other platforms.




- GitHub: [@rawdamostafa01](https://github.com/rawdamostafa01)
