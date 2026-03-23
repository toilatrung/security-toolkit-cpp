#pragma once
#include <string>
#include "../utils/utils.h"

AttackResult brute_force_attack(const std::string& target, int max_length, const std::string& hash_algo = "");
