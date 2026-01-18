#include "a429debug.h"

A429Debug::A429Debug() {}

void A429Debug::printBits(uint32_t word, const std::string &name)
{
    if (!name.empty()) {
        std::cout << "\n=== " << name << " ===" << std::endl;
    }

    std::cout << "Hex: 0x" << std::hex << word << std::dec << std::endl;
    std::cout << "Dec: " << word << std::endl;
    std::cout << "Bits (32->1): ";

    // Mostrar bits con separadores ARINC 429
    for (int i = 31; i >= 0; i--) {
        std::cout << ((word >> i) & 1);
        if (i == 31 || i == 29 || i == 10 || i == 8) {
            std::cout << " ";
        }
    }

    std::cout << "\nFields:" << std::endl;
    std::cout << "  Parity (32):   " << ((word >> 31) & 1) << std::endl;
    std::cout << "  SSM (31-30):   " << ((word >> 29) & 3)
              << " (0x" << std::hex << ((word >> 29) & 3) << std::dec << ")" << std::endl;
    std::cout << "  Data (29-11):  0x" << std::hex << ((word >> 10) & 0x7FFFF)
              << " (" << std::dec << ((word >> 10) & 0x7FFFF) << ")" << std::endl;
    std::cout << "  SDI (10-9):    " << ((word >> 8) & 3) << std::endl;
    std::cout << "  Label (8-1):   0x" << std::hex << (word & 0xFF)
              << " (" << std::dec << (word & 0xFF) << ")" << std::endl;

    std::cout << std::endl;
}

void A429Debug::printBNRData(uint32_t bnrData, const std::string &name)
{
    if (!name.empty()) {
        std::cout << "\n=== BNR Data: " << name << " ===" << std::endl;
    }

    std::cout << "19-bit value: 0x" << std::hex << (bnrData & 0x7FFFF)
              << " (" << std::dec << (bnrData & 0x7FFFF) << ")" << std::endl;

    // Mostrar bits 18-0
    std::cout << "Bits (18-0): ";
    for (int i = 18; i >= 0; i--) {
        std::cout << ((bnrData >> i) & 1);
        if (i == 18) std::cout << " ";  // Separar bit de signo
    }

    std::cout << "\nAnalysis:" << std::endl;
    std::cout << "  Sign bit (18): " << ((bnrData >> 18) & 1)
              << " (" << (((bnrData >> 18) & 1) ? "Negative" : "Positive") << ")" << std::endl;
    std::cout << "  Magnitude (17-0): 0x" << std::hex << (bnrData & 0x3FFFF)
              << " (" << std::dec << (bnrData & 0x3FFFF) << ")" << std::endl;

    std::cout << std::endl;
}
