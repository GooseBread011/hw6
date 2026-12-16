#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        // Add your code here
        unsigned long long w[5] = {0, 0, 0, 0, 0};
        std::size_t str = k.size();
        int index = 4;

        // Track the groups
        while (str > 0 && index >= 0){
          std::size_t group;
          if (str >= 6){
            group = str - 6;
          }
          else {
            group = 0;
          }
        // Hash conversion to base-36 to decimal
        unsigned long long val = 0;
        for (std::size_t i = group; i < str; i++){
          unsigned long long a = letterDigitToNumber(k[i]);
          val = val * 36 + a;
        }
        w[index] = val;
        str = group;
        index--;
      }
      // Combine converted values into r values
      unsigned long long h = 0;
      for (int hash = 0; hash < 5; hash++){
        h += rValues[hash] * w[hash];
      }
      return h;
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
        if (letter >= 'A' && letter <= 'Z'){
          letter = letter - 'A' + 'a';
        }
        if (letter >= 'a' && letter <= 'z'){
          return letter - 'a';
        }
        if (letter >= '0' && letter <= '9'){
          return letter - '0' + 26;
        }
        return 0;
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
