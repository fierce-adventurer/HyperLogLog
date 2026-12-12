#pragma once
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
#include "hash.hpp"

class PrestoHLL {
    int b_;
    uint64_t m_;
    bool is_sparse_ = true;

    std::unordered_map<uint16_t , uint8_t> sparse_;

    std::vector<uint8_t> dense_;
    std::unordered_map<uint16_t , uint8_t> overflow_;

    uint8_t get_reg(uint16_t idx) const {
        auto it = overflow_.find(idx);
        uint8_t high = (it != overflow_.end()) ? it ->second : 0;
        return static_cast<uint8_t>((high << 4) | dense_[idx]);
    }

    void set_reg(uint16_t idx , uint8_t val){
        dense_[idx] = val & 0xF;  
        if((val >> 4) > 0) overflow_[idx] = val >> 4;
    }

    void convert_to_dense(){
        dense_.assign(m_, 0);
        for(auto [idx , val] : sparse_) set_reg(idx, val);
        sparse_.clear();
        is_sparse_ = false;
    }

    public:
        explicit PrestoHLL(int b) : b_(b) {
            if(b < 0 || b > 16) throw std::invalid_argument("b must be in [0, 16]");
            m_ = 1ULL << b_;
        }

        bool is_sparse() const { return is_sparse_; }
        
        void add( const std::string& key){
            uint64_t h = hash_str(key);
            uint16_t idx = (b_ == 0) ? 0 : static_cast<uint16_t>(h >> ( 64 - b_));

            uint64_t mask = (b_ == 0) ? ~0ULL : ((1ULL << (64 - b_)) - 1ULL);
            uint64_t rem = h & mask;
            uint8_t tz = (rem == 0) 
                ? static_cast<uint8_t>(64 - b_) : 
                static_cast<uint8_t>(__builtin_ctzll(rem));
            
            if(is_sparse_){
                if(tz > 0 && tz > sparse_[idx]) sparse_[idx] = tz;
                if(sparse_.size() >= m_ / 4) convert_to_dense();
            }else {
                if(tz > get_reg(idx)) set_reg(idx, tz);
            }
        }

        uint64_t estimate() const {
            double sum = 0.0;
            if(is_sparse_) {
                sum += static_cast<double>(m_ - sparse_.size()); 
                for(auto [idx , val] : sparse_) sum += std::pow(2.0, -static_cast<int>(val));
            }else {
                for(uint64_t i = 0 ;i < m_ ; ++i){
                    sum += std::pow(2.0, -static_cast<int>(get_reg(static_cast<uint16_t>(i))));
            
                }    
            }
            return static_cast<uint64_t>(std::floor(0.79402 * m_ * m_ / sum));

        }
};