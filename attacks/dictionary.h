#pragma once
#include <string>
#include "../utils/utils.h"

AttackResult dictionary_attack(const std::string& target, const std::string& filepath, bool use_rules = false, const std::string& hash_algo = "");
