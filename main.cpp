#include <iostream>
#include "database.h"
#include "auth.h"


using namespace std;



int main() {

    const char* db = "./users.db";
    int option;
    string username, password;
  
  

    cout << "1. Login \n";
    cout << "2. Register \n";

    std::cin >> option;

    switch(option) {

        case 1: {
         cout << "Enter username: ";
         cin >> username;
         cout << "Enter password: ";
         cin >> password;

        int isAuthenticated = loginUser(db, username, password);

        if (isAuthenticated) {
         cout << "Welcome " << username << "!\n";
        cout << "You now have access to the system\n";
    } else {
    cout << "Access denied\n";
    }
        break;
        }

        case 2: {
        cout << "Enter username: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;
        registerUser(db, username, password);
        break;
        }
        default:
        cout << "Choose a valid option!";


    }


    return 0;
}