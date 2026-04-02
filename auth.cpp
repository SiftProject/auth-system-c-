#include <iostream>
#include "database.h"
#include <sqlite3.h>
#include "bcrypt.h"
#include "auth.h"

using namespace std;

bool userExists(const char* s, const std::string& username) {
    sqlite3* DB;
    sqlite3_stmt* stmt;

    int exit = sqlite3_open(s, &DB);
    if (exit != SQLITE_OK) {
        cerr << "Error opening DB\n";
        return false;
    }

    std::string sql = "SELECT 1 FROM USERS WHERE USERNAME=? LIMIT 1;";

    sqlite3_prepare_v2(DB, sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);

    exit = sqlite3_step(stmt);

    bool exists = (exit == SQLITE_ROW);

    sqlite3_finalize(stmt);
    sqlite3_close(DB);

    return exists;
}

int registerUser(const char* dbFile, const std::string& username, const std::string& password) {

    if (userExists(dbFile, username)) {
        cout << "Username already exists\n";
        return 1;  // 
    }

    string hashedPassword = bcrypt::generateHash(password);


    sqlite3* DB;
    if (sqlite3_open(dbFile, &DB) != SQLITE_OK) {
        cerr << "Error opening DB\n";
        return 2;
    }

    sqlite3_stmt* stmt;
    string sql = "INSERT INTO USERS (USERNAME, PASSWORD) VALUES (?, ?);";
    if (sqlite3_prepare_v2(DB, sql.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cerr << "Error preparing statement\n";
        sqlite3_close(DB);
        return 3;
    }
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, hashedPassword.c_str(), -1, SQLITE_STATIC);

   
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        cerr << "Error inserting user\n";
        sqlite3_finalize(stmt);
        sqlite3_close(DB);
        return 4;
    }

    cout << "User registered successfully\n";

   
    sqlite3_finalize(stmt);
    sqlite3_close(DB);

    return 0;  
}

int loginUser(const char* s, const std::string& username, const std::string& password) {
    sqlite3* DB;
    sqlite3_stmt* stmt;

    sqlite3_open(s, &DB);

    std::string sql = "SELECT PASSWORD FROM USERS WHERE USERNAME=?;";
    sqlite3_prepare_v2(DB, sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);

    int exit = sqlite3_step(stmt);

    if (exit == SQLITE_ROW) {
        string storedHash = (const char*)sqlite3_column_text(stmt, 0);

        if (bcrypt::validatePassword(password, storedHash)) {
            cout << "Login successful\n";
            sqlite3_finalize(stmt);
            sqlite3_close(DB);
            return 1;
        }
    }

    std::cout << "Invalid username or password\n";

    sqlite3_finalize(stmt);
    sqlite3_close(DB);
    return 0;
}