#pragma once
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>
#include "hash.hpp"

class HyperLogLog {
    int b_;
    uint64_t m_;
    std::vector<uint8_t> regs_;

    public:
        explicit HyperLogLog(int b) : b_(b){
            if(b < 0 || b > 24) throw std::invalid_argument("b must be in [0, 24]");
            m_ = 1ULL << b_;
            regs_.assign(m_ , 0);
        }

        void add(const std::string& key){
            u_int64_t h = hash_str(key);
            uint64_t idx = (b_ == 0) ? 0 : (h >> (64 - b_));
            u_int64_t rem = h << b_;

            uint8_t rank = (rem == 0) ?
            static_cast<uint8_t>(64 - b_ + 1) 
            : static_cast<uint8_t>(__builtin_clzll(rem) + 1);
            if(rank > regs_[idx]) regs_[idx] = rank;
        }

        uint64_t estimate() const {
            double sum = 0.0;
            for(uint8_t r : regs_) sum += std::pow(2.0, -static_cast<int>(r));
            return static_cast<uint64_t>(std::floor(0.79402 * m_ * m_/sum));
        }
};