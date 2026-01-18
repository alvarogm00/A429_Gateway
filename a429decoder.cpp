#include "a429decoder.h"
#include "a429debug.h"

A429Decoder::A429Decoder(QObject *parent)
    : QObject{parent}
{}

QJsonObject A429Decoder::decode(const A429Packet &packet)
{
    QJsonObject json;

    uint8_t label = packet.getLabel();
    uint32_t rawData = packet.getData();

    json["label"] = QString("0x%1").arg(label, 2, 16, QChar('0')).toUpper();
    json["label_decimal"] = static_cast<int>(label);
    json["parameter"] = getLabelName(label);
    json["raw_hex"] = QString("0x%1").arg(rawData, 5, 16, QChar('0')).toUpper();
    json["raw_decimal"] = static_cast<qint64>(rawData);

    json["sdi"] = static_cast<int>(packet.getSDI());
    json["ssm"] = static_cast<int>(packet.getSSM());
    json["parity_ok"] = packet.isParityValid();

    float value = 0.0f;
    bool signedFormat = isLabelSigned(label);

    switch(label)
    {
    case LABEL_ALTITUDE:
        value = bnrToFloat(rawData, ALTITUDE_RESOLUTION, signedFormat);
        break;
    case LABEL_AIRSPEED:
        value = bnrToFloat(rawData, AIRSPEED_RESOLUTION, signedFormat);
        break;

    case LABEL_HEADING:
        value = bnrToFloat(rawData, HEADING_RESOLUTION, signedFormat);
        break;

    case LABEL_VERT_SPEED:
        value = bnrToFloat(rawData, VERT_SPEED_RESOLUTION, signedFormat);;
        break;

    default:
        qWarning() << "Unknown label:" << QString("0x%1").arg(label, 2, 16, QChar('0'));
        json["value"] = 0.0;
        json["units"] = "unknown";
        break;
    }

    json["value"] = static_cast<double>(value);
    json["units"] = getUnits(label);
    json["format"] = signedFormat ? "signed" : "unsigned";

    qDebug() << "Decoded:" << json["parameter"].toString()
             << "=" << json["value"].toDouble()
             << json["units"].toString();

    return json;
}

float A429Decoder::bnrToFloat(uint32_t bnrData, float resolution, bool isSigned) const
{
    A429Debug::printBNRData(bnrData, "Data to be decoded");

    if (!isSigned)
    {
        uint32_t magnitude = bnrData & BNR_DATA_MASK;
        return static_cast<float>(magnitude) * resolution;
    }

    bool isNegative = (bnrData & BNR_SIGN_BIT) != 0;
    uint32_t magnitude = bnrData & BNR_MAGNITUDE_MASK;  // 18 bits

    float value = static_cast<float>(magnitude) * resolution;

    if (isNegative)
    {
        value = -value;
    }

    return value;
}

QString A429Decoder::getLabelName(uint8_t label) const
{
    switch (label)
    {
        case LABEL_ALTITUDE:   return "Altitude";
        case LABEL_AIRSPEED:   return "Airspeed";
        case LABEL_HEADING:    return "Heading";
        case LABEL_VERT_SPEED: return "Vertical Speed";
        default:               return "Unknown";
    }
}

QString A429Decoder::getUnits(uint8_t label) const
{
    switch (label)
    {
        case LABEL_ALTITUDE:   return "ft";
        case LABEL_AIRSPEED:   return "kts";
        case LABEL_HEADING:    return "deg";
        case LABEL_VERT_SPEED: return "ft/min";
        default:               return "";
    }
}

bool A429Decoder::isLabelSigned(uint8_t label) const
{
    switch(label)
    {
    case LABEL_VERT_SPEED:
        return true;
    case LABEL_AIRSPEED:
    case LABEL_ALTITUDE:
    case LABEL_HEADING:
        return false;
    default:
        return true;
    }
}
