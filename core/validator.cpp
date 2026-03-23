#include "validator.h"
#include <iostream>
#include <vector>
#include <cctype>

using namespace std;

bool validate_password(const string& password) {
    if (password.length() < 8) {
        cout << "fail (length < 8)\n";
        return false;
    }
    
    bool has_lower = false, has_upper = false, has_digit = false, has_special = false;
    string specials = "!@#$%^&*()_+-=[]{}|;':\",./<>?";

    for (char c : password) {
        if (islower(c)) has_lower = true;
        else if (isupper(c)) has_upper = true;
        else if (isdigit(c)) has_digit = true;
        else if (specials.find(c) != string::npos) has_special = true;
        else if (!isalnum(c)) has_special = true; 
    }
    
    if (!has_lower || !has_upper || !has_digit || !has_special) {
        cout << "fail (missing required character types)\n";
        return false;
    }
    
    for (size_t i = 0; i + 3 < password.length(); ++i) {
        if (password[i] == password[i+1] && password[i+1] == password[i+2] && password[i+2] == password[i+3]) {
            cout << "fail (repeating character pattern detected)\n";
            return false;
        }
        if (password[i] == password[i+2] && password[i+1] == password[i+3]) {
            cout << "fail (repeating sequence pattern detected)\n";
            return false;
        }
    }
    
    vector<string> blacklist = {"Password123!", "Admin1234@", "Qwerty1234!"};
    for (const string& bad : blacklist) {
        if (password == bad) {
            cout << "fail (found in blacklist)\n";
            return false;
        }
    }
    
    cout << "success (password is strong)\n";
    return true;
}
