#ifndef A429SIMULATOR_H
#define A429SIMULATOR_H

#include "A429Packet.h"
#include <QObject>
#include <QTimer>
#include <random>

class A429Simulator : public QObject
{
    Q_OBJECT
public:
    explicit A429Simulator(QObject *parent = nullptr);
    ~A429Simulator();
    void start(int intervalMs = 100);
    void stop();

signals:
    void packetGenerated(const A429Packet& packet);

private slots:
    void generateData();

private:
    QTimer* m_timer;
    std::mt19937 m_rng;

    // Simulated flight parameters
    float m_altitude;      // feet
    float m_speed;         // knots
    float m_heading;       // degrees (0-360)
    float m_verticalSpeed; // feet per minute

    // ARINC 429 Standard Labels (octal representation in hex)
    static constexpr uint8_t LABEL_ALTITUDE = 0x65;
    static constexpr uint8_t LABEL_AIRSPEED = 0x66;
    static constexpr uint8_t LABEL_HEADING = 0x24;
    static constexpr uint8_t LABEL_VERT_SPEED = 0x85;  // Vertical Speed

    // Flight parameter limits
    static constexpr float MIN_ALTITUDE = 0.0f;
    static constexpr float MAX_ALTITUDE = 45000.0f;
    static constexpr float MIN_AIRSPEED = 0.0f;
    static constexpr float MAX_AIRSPEED = 500.0f;
    static constexpr float MIN_VERT_SPEED = -6000.0f;
    static constexpr float MAX_VERT_SPEED = 6000.0f;

    // BNR resolutions (as per ARINC 429 specification)
    static constexpr float ALTITUDE_RESOLUTION = 1.0f;     // 1 ft/bit
    static constexpr float AIRSPEED_RESOLUTION = 0.5f;     // 0.5 kts/bit
    static constexpr float HEADING_RESOLUTION = 0.1f;      // 0.1 deg/bit
    static constexpr float VERT_SPEED_RESOLUTION = 10.0f;  // 10 ft/min/bit

    // Convert float value to BNR (Binary Number Representation)
    uint32_t floatToBNR(float value, float resolution, bool isSigned) const;
};

#endif // A429SIMULATOR_H
