#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <string>
#include <cstddef>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] {
        983132572,
        1468777056,
        552714139,
        984953261,
        261934300
    };

    MyStringHash(bool debug = true)
    {
        if(false == debug) {
            generateRValues();
        }
    }

    HASH_INDEX_T operator()(const std::string& k) const
    {
        unsigned long long w[5] = {0, 0, 0, 0, 0};
        int end = static_cast<int>(k.size());

        for(int i = 4; i >= 0 && end > 0; --i) {
            int start = (end >= 6) ? end - 6 : 0;

            for(int j = start; j < end; ++j) {
                w[i] = w[i] * 36ULL + letterDigitToNumber(k[j]);
            }

            end = start;
        }

        unsigned long long result = 0;

        for(int i = 0; i < 5; ++i) {
            result +=
                static_cast<unsigned long long>(rValues[i]) * w[i];
        }

        return static_cast<HASH_INDEX_T>(result);
    }

    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        if(letter >= 'A' && letter <= 'Z') {
            letter = letter - 'A' + 'a';
        }

        if(letter >= '0' && letter <= '9') {
            return letter - '0' + 26;
        }

        return letter - 'a';
    }

    void generateRValues()
    {
        unsigned seed =
            std::chrono::system_clock::now()
                .time_since_epoch().count();

        std::mt19937 generator(seed);

        for(int i = 0; i < 5; ++i) {
            rValues[i] = generator();
        }
    }
};

#endif