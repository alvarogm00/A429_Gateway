#include <QCoreApplication>  // ✅ Aplicación de consola (sin GUI)
#include "A429Simulator.h"
#include "A429Decoder.h"
#include "TCPServer.h"

// Configuration constants
namespace Config {
constexpr int SIMULATION_INTERVAL_MS = 1000;
constexpr quint16 TCP_PORT = 8429;           }

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    app.setApplicationName("ARINC429 Gateway");
    app.setApplicationVersion("1.0");

    qDebug() << "========================================";
    qDebug() << "  ARINC 429 Gateway v1.0";
    qDebug() << "========================================";
    qDebug() << "";

    A429Simulator simulator;
    A429Decoder decoder;
    TCPServer server;

    // Pipeline: Simulator -> Decoder -> TCP Server
    // When simulator generates A429 packet, decode it and broadcast via TCP
    QObject::connect(&simulator, &A429Simulator::packetGenerated,
                     [&decoder, &server](const A429Packet& packet) {
                         // Decode ARINC 429 packet to human-readable JSON
                         QJsonObject decoded = decoder.decode(packet);

                         // Broadcast to all connected TCP clients
                         server.broadcastData(decoded);
                     });

    // Log client connections
    QObject::connect(&server, &TCPServer::clientConnected,
                     [](const QString& address) {
                         qDebug() << ">>> New client connected:" << address;
                     });

    QObject::connect(&server, &TCPServer::clientDisconnected,
                     [](const QString& address) {
                         qDebug() << "<<< Client disconnected:" << address;
                     });

    if (!server.start(Config::TCP_PORT)) {
        qCritical() << "Failed to start TCP server. Exiting.";
        return 1;
    }

    qDebug() << "";
    qDebug() << "Configuration:";
    qDebug() << "  - Simulation rate:" << Config::SIMULATION_INTERVAL_MS << "ms";
    qDebug() << "  - TCP Port:" << Config::TCP_PORT;
    qDebug() << "";

    simulator.start(Config::SIMULATION_INTERVAL_MS);

    qDebug() << "Gateway is running...";
    qDebug() << "Clients can connect to port" << Config::TCP_PORT;
    qDebug() << "Press Ctrl+C to stop.";
    qDebug() << "";

    return app.exec();
}
