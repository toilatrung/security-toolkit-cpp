#include "brute_force.h"
#include "../crypto/hash_utils.h"
#include <chrono>

using namespace std;
using namespace std::chrono;

bool brute_force_recursive(const string& target, const string& charset, string& current, int max_length, long long& attempts, high_resolution_clock::time_point start_time, AttackResult& final_res, const string& hash_algo) {
    if (current.length() > 0) {
        attempts++;
        string test_val = current;
        if (!hash_algo.empty()) {
            test_val = compute_hash(current, hash_algo);
        }
        
        if (test_val == target) {
            final_res = calc_stats(start_time, attempts, true);
            return true;
        }
    }
    
    if (current.length() == max_length) return false;
    
    for (char c : charset) {
        current.push_back(c);
        if (brute_force_recursive(target, charset, current, max_length, attempts, start_time, final_res, hash_algo)) {
            return true;
        }
        current.pop_back();
    }
    return false;
}

AttackResult brute_force_attack(const string& target, int max_length, const string& hash_algo) {
    string charset = "abcdefghijklmnopqrstuvwxyz0123456789";
    long long attempts = 0;
    auto start = start_timer();
    AttackResult res = {false, 0, 0.0, 0.0};
    string current = "";
    
    if (!brute_force_recursive(target, charset, current, max_length, attempts, start, res, hash_algo)) {
        res = calc_stats(start, attempts, false);
    }
    return res;
}
