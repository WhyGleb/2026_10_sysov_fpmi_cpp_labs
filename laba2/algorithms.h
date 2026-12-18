#pragma once
#include <cmath>


inline bool prov(long long p) {
    if (p < 2) return false;
    for (long long i = 2; i <= std::sqrt(p); i++) {
        if (p % i == 0)
            return false;
    }
    return true;
}
