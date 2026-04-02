#include <sqlite3.h>
#include <iostream>
#include <exception>

using std::string;
using std::cerr;
using std::cout;

 int createDB(const char* s);
 int createTable(const char* s);



 int createDB(const char* s) {
    sqlite3* DB;
    int exit = sqlite3_open(s, &DB);

    if (exit != SQLITE_OK) {
        cout << "Error opening DB\n";
        return exit;
    }

    sqlite3_close(DB);
    return 0;
}

 int createTable(const char* s) {
    sqlite3* DB;

    string sql = "CREATE TABLE IF NOT EXISTS USERS("
                 "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                 "USERNAME TEXT NOT NULL, "
                 "PASSWORD TEXT NOT NULL);";

    try {
        int exit = sqlite3_open(s, &DB);



        if (exit != SQLITE_OK) {
            cerr << "Error opening DB\n";
            return exit;
        }

        char* messageError = nullptr;
        exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);

        if (exit != SQLITE_OK) {
            cerr << "Error creating table\n";
            sqlite3_free(messageError);
        } else {
            cout << "Table created\n";
        }

        sqlite3_close(DB);
    }
    catch (const std::exception& e) {
        cerr << e.what();
    }

    return 0;
}