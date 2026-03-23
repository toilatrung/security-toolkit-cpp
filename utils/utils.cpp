#include "utils.h"
#include <iostream>
#include <iomanip>

using namespace std;
using namespace std::chrono;

void print_result(const string& mode, const string& target, const AttackResult& res) {
    cout << "Mode: " << mode << "\n";
    cout << "Target: " << target << "\n";
    cout << "Result: " << (res.found ? "found" : "not found") << "\n";
    cout << "Attempts: " << res.attempts << "\n";
    cout << fixed << setprecision(4);
    cout << "Time: " << res.time_seconds << " seconds\n";
    cout << "Attempts/sec: " << res.attempts_per_sec << "\n\n";
}

high_resolution_clock::time_point start_timer() {
    return high_resolution_clock::now();
}
