#include <cassert>
#include <iostream>
#include <string>
#include "hll.hpp"
#include "presto_hll.hpp"

int main(){
    PrestoHLL small(12);
    for (int i = 0; i < 100; ++i) {
        small.add("item_" + std::to_string(i));
    }
    small.estimate();
    assert(small.is_sparse());
    std::cout << "[Sparse mode, actual=100] Presto estimate: " << small.estimate() << '\n';

    HyperLogLog basic(12);
    PrestoHLL presto(12);

    constexpr int N = 100000;
    for (int i = 0; i < N; ++i) {
        std::string key = "user_" + std::to_string(i);
        basic.add(key);
        basic.add(key);   
        presto.add(key);
        presto.add(key);
    }

    assert(!presto.is_sparse());
    std::cout << "[Dense mode,  actual=" << N << "] "
                << "Basic HLL: " << basic.estimate()
                << " | Presto HLL: " << presto.estimate() << '\n';
    return 0;

}