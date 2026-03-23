#include <iostream>
#include <string>
#include <algorithm>
#include "attacks/dictionary.h"
#include "attacks/brute_force.h"
#include "core/generator.h"
#include "core/validator.h"
#include "benchmark/benchmark.h"
#include "utils/utils.h"

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage:\n";
        cout << "  " << argv[0] << " dictionary <target> <file> [--rules] [--hash md5|sha1|sha256]\n";
        cout << "  " << argv[0] << " brute <target> <max_length> [--hash md5|sha1|sha256]\n";
        cout << "  " << argv[0] << " generate <length>\n";
        cout << "  " << argv[0] << " validate <password>\n";
        cout << "  " << argv[0] << " benchmark\n";
        return 1;
    }

    string command = argv[1];

    bool use_rules = false;
    string hash_algo = "";

    for (int i = 2; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--rules") use_rules = true;
        else if (arg == "--hash" && i + 1 < argc) {
            hash_algo = argv[i + 1];
            // Normalize to lower case just in case
            transform(hash_algo.begin(), hash_algo.end(), hash_algo.begin(), ::tolower);
            i++; 
        }
    }

    if (command == "dictionary" && argc >= 4) {
        string target = argv[2];
        string file = argv[3];
        // Ensure that target parsing avoids seeing flag as target
        if (target == "--rules" || target == "--hash") {
            cout << "Invalid argument ordering. Target and file must come before flags.\n";
            return 1;
        }
        AttackResult res = dictionary_attack(target, file, use_rules, hash_algo);
        print_result("dictionary", target, res);
    } 
    else if (command == "brute" && argc >= 4) {
        string target = argv[2];
        int max_len = stoi(argv[3]);
        if (target == "--rules" || target == "--hash") {
            cout << "Invalid argument ordering. Target and max_length must come before flags.\n";
            return 1;
        }
        AttackResult res = brute_force_attack(target, max_len, hash_algo);
        print_result("brute", target, res);
    } 
    else if (command == "generate" && argc >= 3) {
        int length = stoi(argv[2]);
        string pwd = generate_password(length);
        if (!pwd.empty()) {
            cout << pwd << "\n";
        }
    } 
    else if (command == "validate" && argc >= 3) {
        string pwd = argv[2];
        validate_password(pwd);
    } 
    else if (command == "benchmark") {
        run_benchmark();
    } 
    else {
        cout << "Invalid command or arguments.\n";
    }

    return 0;
}
