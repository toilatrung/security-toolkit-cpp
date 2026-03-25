#include "generator.h"
#include <iostream>
#include <random>
#include <algorithm>

using namespace std;

string generate_password(int length) {
    if (length < 8) {
        cerr << "Error: Password length must be >= 8\n";
        return "";
    }
    string lowers = "abcdefghijklmnopqrstuvwxyz";
    string uppers = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string digits = "0123456789";
    string specials = "!@#$%^&*()_+-=[]{}|;':\",./<>?";
    string all_chars = lowers + uppers + digits + specials;
    
    random_device crypto_gen; // Cryptographically secure non-deterministic random number generator
    
    string pwd = "";
    uniform_int_distribution<> d_low(0, lowers.size() - 1);
    uniform_int_distribution<> d_up(0, uppers.size() - 1);
    uniform_int_distribution<> d_dig(0, digits.size() - 1);
    uniform_int_distribution<> d_spec(0, specials.size() - 1);
    uniform_int_distribution<> d_all(0, all_chars.size() - 1);
    
    pwd += lowers[d_low(crypto_gen)];
    pwd += uppers[d_up(crypto_gen)];
    pwd += digits[d_dig(crypto_gen)];
    pwd += specials[d_spec(crypto_gen)];
    
    for (int i = 4; i < length; ++i) {
        pwd += all_chars[d_all(crypto_gen)];
    }
    
    // std::shuffle takes generator by reference, so random_device works directly
    shuffle(pwd.begin(), pwd.end(), crypto_gen);
    return pwd;
}
