#include "dictionary.h"
#include "../rules/rules.h"
#include "../crypto/hash_utils.h"
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

AttackResult dictionary_attack(const string& target, const string& filepath, bool use_rules, const string& hash_algo) {
    ifstream file(filepath);
    if (!file.is_open()) {
        cerr << "Error: Cannot open dictionary file " << filepath << "\n";
        return {false, 0, 0.0, 0.0};
    }

    long long attempts = 0;
    string line;
    auto start = start_timer();
    
    while (getline(file, line)) {
        size_t endpos = line.find_last_not_of(" \n\r\t");
        if (endpos != string::npos) line = line.substr(0, endpos + 1);
        else line.clear();
        
        if (line.empty()) continue;

        vector<string> candidates;
        if (use_rules) {
            candidates = generate_variations(line);
        } else {
            candidates.push_back(line);
        }

        for (const string& cand : candidates) {
            attempts++;
            string test_val = cand;
            if (!hash_algo.empty()) {
                test_val = compute_hash(cand, hash_algo);
            }
            if (test_val == target) {
                return calc_stats(start, attempts, true);
            }
        }
    }
    
    return calc_stats(start, attempts, false);
}
