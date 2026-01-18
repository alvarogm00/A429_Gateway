#ifndef A429PACKET_H
#define A429PACKET_H

#include <cstdint>
#include <string>

class A429Packet
{
public:
    // Constructor
    A429Packet(uint32_t word = 0);

    // Crear paquete desde componentes
    static A429Packet create(uint8_t label, uint8_t sdi, uint32_t data,
                             uint8_t ssm);

    // Getters
    uint8_t getLabel() const;
    uint8_t getSDI() const;      // Source/Destination Identifier
    uint32_t getData() const;     // 19 bits de datos
    uint8_t getSSM() const;       // Sign/Status Matrix
    bool getParity() const;
    uint32_t getRawWord() const;

    bool isParityValid() const;

    // Conversión a string para debugging
    std::string toString() const;

    // Serialización para envío TCP
    uint32_t serialize() const;
    static A429Packet deserialize(uint32_t word);

private:
    uint32_t m_word;  // Palabra completa de 32 bits

    // ARINC 429 Protocol Constants
    // Bit layout: | P(1) | SSM(2) | DATA(19) | SDI(2) | LABEL(8) |
    static constexpr uint8_t LABEL_BITS = 8;
    static constexpr uint8_t LABEL_SHIFT = 0;
    static constexpr uint32_t LABEL_MASK = 0xFF;  // 8 bits

    static constexpr uint8_t SDI_BITS = 2;
    static constexpr uint8_t SDI_SHIFT = 8;
    static constexpr uint32_t SDI_MASK = 0x03;  // 2 bits

    static constexpr uint8_t DATA_BITS = 19;
    static constexpr uint8_t DATA_SHIFT = 10;
    static constexpr uint32_t DATA_MASK = 0x7FFFF;  // 19 bits

    static constexpr uint8_t SSM_BITS = 2;
    static constexpr uint8_t SSM_SHIFT = 29;
    static constexpr uint32_t SSM_MASK = 0x03;  // 2 bits

    static constexpr uint8_t PARITY_SHIFT = 31;
    static constexpr uint32_t PARITY_MASK = 0x01;  // 1 bit

    // Calcular paridad (número impar de 1s)
    static bool calculateOddParity(uint32_t word);
};

#endif // A429PACKET_H
