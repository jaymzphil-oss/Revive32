// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <string>

namespace donation {
constexpr char address[] = "RYJn3QtK5k9hL6mTwaV15gFBg2tdvSjQXE";
constexpr char default_rate[] = "2";
constexpr unsigned scale = 10000;

// Accept percentages to 0.01% without rounding or locale-dependent conversion.
inline int parse(const std::string &input) {
    auto dot = input.find('.');
    auto digits = dot == std::string::npos ? input.size() : dot;
    if (!digits || digits > 3 || (digits > 1 && input[0] == '0')) return -1;
    if (dot != std::string::npos &&
        (input.size() <= dot+1 || input.size() > dot+3)) return -1;
    int n = 0;
    for (size_t i=0; i<input.size(); ++i) {
        if (i == dot) continue;
        if (input[i] < '0' || input[i] > '9') return -1;
        n = n*10 + input[i]-'0';
    }
    if (dot == std::string::npos) n *= 100;
    else if (input.size() == dot+2) n *= 10;
    return n <= static_cast<int>(scale) ? n : -1;
}

// Called once per equal-size work assignment under the scheduler lock.
// An unavailable donation slot is consumed, so no debt accrues.
struct Scheduler {
    unsigned credit = 0;
    unsigned long long missed = 0;
    bool take(unsigned rate, bool developer_ready) {
        credit += rate;
        if (credit < scale) return false;
        credit -= scale;
        if (!developer_ready) ++missed;
        return developer_ready;
    }
};
}
