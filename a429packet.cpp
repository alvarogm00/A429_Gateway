#include "a429packet.h"
#include "a429debug.h"

#include <sstream>
#include <iomanip>
#include <bitset>

A429Packet::A429Packet(uint32_t word) : m_word(word) {}

A429Packet A429Packet::create(uint8_t label, uint8_t sdi, uint32_t data,
                              uint8_t ssm)
{
    uint32_t word = 0;

    // Label (8 bits)
    word |= (label & LABEL_MASK);

    // SDI (2 bits) - Source/Destination Identifier
    word |= ((sdi & SDI_MASK) << SDI_SHIFT);

    // Data (19 bits) - Payload
    word |= ((data & DATA_MASK) << DATA_SHIFT);

    // SSM (2 bits) - Sign/Status Matrix
    word |= ((ssm & SSM_MASK) << SSM_SHIFT);

    // Parity (1 bit) - Odd parity for error detection
    bool parity = calculateOddParity(word & 0x7FFFFFFF);  // Sin bit 32
    if(parity)
    {
        word |= (1 << PARITY_SHIFT);  // PARITY_SHIFT = 31
    }

    A429Debug::printBits(word, "PACKET CREATED");
    A429Debug::printBNRData(data, "Original BNR Data");

    return A429Packet(word);
}

uint8_t A429Packet::getLabel() const
{
    return static_cast<uint8_t>(m_word & 0xFF);
}

uint8_t A429Packet::getSDI() const
{
    return (m_word >> SDI_SHIFT) & SDI_MASK;
}

uint32_t A429Packet::getData() const
{
    return (m_word >> DATA_SHIFT) & DATA_MASK;
}

uint8_t A429Packet::getSSM() const
{
    return (m_word >> SSM_SHIFT) & SSM_MASK;
}

bool A429Packet::getParity() const
{
    return (m_word >> PARITY_SHIFT) & PARITY_MASK;
}

uint32_t A429Packet::getRawWord() const {
    return m_word;
}

std::string A429Packet::toString() const
{
    std::ostringstream oss;
    oss << "A429[Label:0x" << std::hex << std::setw(2) << std::setfill('0')
        << static_cast<int>(getLabel())
        << " SDI:" << std::dec << static_cast<int>(getSDI())
        << " Data:0x" << std::hex << std::setw(5) << getData()
        << " SSM:" << std::dec << static_cast<int>(getSSM())
        << " P:" << getParity() << "]";
    return oss.str();
}

uint32_t A429Packet::serialize() const {
    return m_word;
}

A429Packet A429Packet::deserialize(uint32_t word) {
    return A429Packet(word);
}

bool A429Packet::calculateOddParity(uint32_t word)
{
    // Paridad impar: número impar de bits 1 = paridad 1
    uint32_t count = 0;
    uint32_t temp = word;

    while (temp) {
        count += temp & 1;
        temp >>= 1;
    }

    return (count % 2) == 1;  // Impar = 1
}

bool A429Packet::isParityValid() const
{
    uint32_t wordWithoutParity = m_word & 0x7FFFFFFF;
    bool calculatedParity = calculateOddParity(wordWithoutParity);
    return (calculatedParity == getParity());
}
