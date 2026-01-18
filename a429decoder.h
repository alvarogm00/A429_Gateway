#ifndef A429DECODER_H
#define A429DECODER_H

#include "A429Packet.h"
#include <QObject>
#include <QString>
#include <QJsonObject>

class A429Decoder : public QObject
{
    Q_OBJECT
public:
    explicit A429Decoder(QObject *parent = nullptr);

    //Decodificar paquete a JSON
    QJsonObject decode(const A429Packet& packet);

private:
    static constexpr uint8_t LABEL_ALTITUDE = 0x65;
    static constexpr uint8_t LABEL_AIRSPEED = 0x66;
    static constexpr uint8_t LABEL_HEADING = 0x24;
    static constexpr uint8_t LABEL_VERT_SPEED = 0x85;

    // BNR resolutions (must match simulator)
    static constexpr float ALTITUDE_RESOLUTION = 1.0f; // 1ft/bit
    static constexpr float AIRSPEED_RESOLUTION = 0.5f; // 0.5kts/bit
    static constexpr float HEADING_RESOLUTION = 0.1f; // 0.1deg/bit
    static constexpr float VERT_SPEED_RESOLUTION = 10.0f; // 10ft/min/bit

    // BNR sign bit position (bit 18 in 19-bit field)
    static constexpr uint32_t BNR_SIGN_BIT = 0x40000;
    static constexpr uint32_t BNR_DATA_MASK = 0x7FFFF; // 19 bits
    static constexpr uint32_t BNR_MAGNITUDE_MASK = 0x3FFFF; // 18 bits de magnitud

    float bnrToFloat(uint32_t bnrData, float resolution, bool isSigned = true) const;

    QString getLabelName(uint8_t label) const;

    QString getUnits(uint8_t label) const;

    bool isLabelSigned(uint8_t label) const;
};

#endif // A429DECODER_H
