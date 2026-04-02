#pragma once
#include <string>

int registerUser(const char* filename, const std::string& username, const std::string& password);
int loginUser(const char* filename, const std::string& username, const std::string& password);
bool userExists(const char* s, const std::string& username);
