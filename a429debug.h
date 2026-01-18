#ifndef A429DEBUG_H
#define A429DEBUG_H

#include <iostream>
#include <cstdint>
#include <string>

class A429Debug
{
public:
    A429Debug();

public:
    static void printBits(uint32_t word, const std::string& name = "");
    static void printBNRData(uint32_t bnrData, const std::string& name = "");
};

#endif // A429DEBUG_H
