#include "validator.h"
#include <iostream>
#include <vector>
#include <cctype>

using namespace std;

bool validate_password(const string& password) {
    if (password.length() < 8) {
        cout << "Insecure: Length is less than 8 characters.\n";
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
        cout << "Insecure: Missing one or more required character categories.\n";
        return false;
    }
    
    // Check for patterns like 'aaaa'
    for (size_t i = 0; i + 3 < password.length(); ++i) {
        if (password[i] == password[i+1] && password[i+1] == password[i+2] && password[i+2] == password[i+3]) {
            cout << "Insecure: Contains predictable patterns (repeated characters).\n";
            return false;
        }
    }

    // Check for patterns like '121212'
    for (size_t i = 0; i + 5 < password.length(); ++i) {
        if (password[i] == password[i+2] && password[i+2] == password[i+4] &&
            password[i+1] == password[i+3] && password[i+3] == password[i+5]) {
            cout << "Insecure: Contains predictable patterns (repeated sequences).\n";
            return false;
        }
    }
    
    vector<string> blacklist = {"12345678", "password", "qwerty"};
    for (const string& bad : blacklist) {
        if (password == bad) {
            cout << "Insecure: Found in a blacklist of common passwords.\n";
            return false;
        }
    }
    
    cout << "Secure: Password passes all tests.\n";
    return true;
}
