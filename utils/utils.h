#pragma once
#include <string>
#include <chrono>

struct AttackResult {
    bool found;
    long long attempts;
    double time_seconds;
    double attempts_per_sec;
};

void print_result(const std::string& mode, const std::string& target, const AttackResult& res);

std::chrono::high_resolution_clock::time_point start_timer();

template <typename TimePoint>
AttackResult calc_stats(TimePoint start_time, long long attempts, bool found) {
    auto end_time = std::chrono::high_resolution_clock::now();
    double time_seconds = std::chrono::duration<double>(end_time - start_time).count();
    double aps = time_seconds > 0 ? (attempts / time_seconds) : 0;
    return {found, attempts, time_seconds, aps};
}
