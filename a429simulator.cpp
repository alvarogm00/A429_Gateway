#include "a429simulator.h"
#include "a429debug.h"

#include <QDebug>
#include <cmath>

A429Simulator::A429Simulator(QObject* parent)
    : QObject(parent)
    , m_timer(new QTimer(this))
    , m_rng(std::random_device{}())
    , m_altitude(10000.0f)
    , m_speed(250.0f)
    , m_heading(90.0f)
    , m_verticalSpeed(0.0f)
{
    connect(m_timer, &QTimer::timeout, this, &A429Simulator::generateData);
}

A429Simulator::~A429Simulator()
{
    stop();
}

void A429Simulator::start(int intervalMs)
{
    qDebug() << "Starting A429 Simulator...";
    qDebug() << "Generating packets every" << intervalMs << "ms";
    m_timer->start(intervalMs);
}

void A429Simulator::stop()
{
    m_timer->stop();
    qDebug() << "A429 Simulator stopped";
}

void A429Simulator::generateData()
{
    std::uniform_real_distribution<float> altDist(-50.0f, 50.0f);
    std::uniform_real_distribution<float> spdDist(-2.0f, 2.0f);
    std::uniform_real_distribution<float> hdgDist(-1.0f, 1.0f);
    std::uniform_real_distribution<float> vsDist(-100.0f, 100.0f);

    m_altitude += altDist(m_rng);
    m_speed += spdDist(m_rng);
    m_heading += hdgDist(m_rng);
    m_verticalSpeed += vsDist(m_rng);

    m_altitude = std::max(MIN_ALTITUDE, std::min(MAX_ALTITUDE, m_altitude));
    m_speed = std::max(MIN_AIRSPEED, std::min(MAX_AIRSPEED, m_speed));
    m_heading = fmod(m_heading + 360.0f, 360.0f);  // Wrap around 0-360
    m_verticalSpeed = std::max(MIN_VERT_SPEED, std::min(MAX_VERT_SPEED, m_verticalSpeed));

    // Altitude packet
    uint32_t altData = floatToBNR(m_altitude, ALTITUDE_RESOLUTION, false);
    A429Packet altPacket = A429Packet::create(
        LABEL_ALTITUDE,
        0,  // SDI = 0
        altData,
        0  // SSM = Normal Operation
        );
    emit packetGenerated(altPacket);

    // Airspeed packet
    uint32_t spdData = floatToBNR(m_speed, AIRSPEED_RESOLUTION, false);
    A429Packet spdPacket = A429Packet::create(
        LABEL_AIRSPEED,
        0,
        spdData,
        0
        );
    emit packetGenerated(spdPacket);

    // Heading packet
    uint32_t hdgData = floatToBNR(m_heading, HEADING_RESOLUTION, false);
    A429Packet hdgPacket = A429Packet::create(
        LABEL_HEADING,
        0,
        hdgData,
        0
        );
    emit packetGenerated(hdgPacket);

    // Vertical Speed packet
    int32_t vsData = floatToBNR(m_verticalSpeed, VERT_SPEED_RESOLUTION, true);
    A429Packet vsPacket = A429Packet::create(
        LABEL_VERT_SPEED,
        0,
        vsData,
        0
        );
    emit packetGenerated(vsPacket);
}

uint32_t A429Simulator::floatToBNR(float value, float resolution, bool isSigned) const
{
    double scaledValue = value / resolution;
    int64_t scaled = static_cast<int64_t>(std::round(scaledValue));

    const int64_t MAX_UNSIGNED = 524287;    // 2^19 - 1
    const int64_t MAX_POS_SIGNED = 262143;  // 2^18 - 1
    const int64_t MAX_NEG_SIGNED = -262144; // -2^18

    uint32_t dataField;

    if (isSigned)
    {
        if (scaled > MAX_POS_SIGNED) scaled = MAX_POS_SIGNED;
        if (scaled < MAX_NEG_SIGNED) scaled = MAX_NEG_SIGNED;

        // Bit de signo (bit 29 en palabra final = bit 19 en dataField)
        bool isNegative = (scaled < 0);
        uint32_t magnitude = static_cast<uint32_t>(std::abs(scaled));

        dataField = magnitude & 0x3FFFF;
        if (isNegative)
        {
            dataField |= (1 << 18);
        }

        dataField &= 0x7FFFF;
    }
    else
    {
        if (scaled > MAX_UNSIGNED) scaled = MAX_UNSIGNED;
        if (scaled < 0) scaled = 0;

        dataField = static_cast<uint32_t>(scaled) & 0x7FFFF;
    }

    std::cout << "\n=== FLOAT TO BNR ===" << std::endl;
    std::cout << "Input value: " << value << std::endl;
    std::cout << "Resolution: " << resolution << std::endl;
    std::cout << "Scaled: " << scaledValue << std::endl;
    std::cout << "Rounded: " << static_cast<int32_t>(std::round(scaledValue)) << std::endl;
    A429Debug::printBNRData(dataField, "Generated BNR");

    return dataField;
}
