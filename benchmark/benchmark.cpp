#include "benchmark.h"
#include "../attacks/dictionary.h"
#include "../attacks/brute_force.h"
#include "../utils/utils.h"
#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

void run_benchmark() {
    vector<string> tests = {
        "1234", "abc1", "a1b2", "Xy9!", "rand"
    };
    
    string dummy_dict = "benchmark_dict.txt";
    ofstream out(dummy_dict);
    for(const auto& t : tests) {
        out << t << "\n";
    }
    out << "other_pass\n";
    out.close();
    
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
