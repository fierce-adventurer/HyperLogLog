#pragma once
#include <cstdint>
#include <string>

inline uint64_t hash_str(const std::string& s){
    uint64_t h = 14695981039346656037ULL;
    for(unsigned char c : s){
        h = (h ^ c) * 1099511628211ULL;
    }

    h ^= h >> 30;
    h *= 0xbf58476d1ce4e5b9ULL;
    h ^= h >> 27;
    h *= 0x94d049bb133111ebULL;
    return h ^ (h >> 31);
}