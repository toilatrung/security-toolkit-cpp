#include "benchmark.h"
#include "../attacks/dictionary.h"
#include "../attacks/brute_force.h"
#include "../utils/utils.h"
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

void run_benchmark() {
    vector<string> tests;
    ifstream file("passwords.txt");
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            if (!line.empty()) {
                tests.push_back(line);
            }
        }
        file.close();
    } else {
        cout << "Could not open passwords.txt, using default tests." << endl;
        tests = {
            "1234", "abc1", "a1b2", "Xy9!", "TrungTQ@9999"
        };
    }
    
    string dummy_dict = "data/10k-most-common.txt";
    
    cout << "========== BENCHMARK SUMMARY ==========\n\n";
    for (const string& pwd : tests) {
        cout << "Testing Password: " << pwd << "\n";
        
        AttackResult dict_res = dictionary_attack(pwd, dummy_dict);
        print_result("dictionary", pwd, dict_res);
        
        AttackResult bf_res = brute_force_attack(pwd, 4);
        print_result("brute", pwd, bf_res);
        
        cout << "--------------------------------------\n";
    }
}
