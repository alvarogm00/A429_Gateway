#ifndef TCPSERVER_H
#define TCPSERVER_H

#include <QObject>
#include <QtNetwork/QTcpServer>
#include <QtNetwork/QTcpSocket>
#include <QList>
#include <QJsonObject>

class TCPServer : public QObject
{
    Q_OBJECT
public:
    explicit TCPServer(QObject* parent = nullptr);
    ~TCPServer();

    bool start(quint16 port = DEFAULT_PORT);
    void stop();

    void broadcastData(const QJsonObject& data);
    int clientCount() const;

    // Default ARINC 429 Gateway port
    static constexpr quint16 DEFAULT_PORT = 8429;

    // Message delimiter for TCP stream
    static constexpr char MESSAGE_DELIMITER = '\n';

signals:
    void clientConnected(const QString& address);
    void clientDisconnected(const QString& address);
    void serverStarted(quint16 port);
    void serverStopped();
    void errorOccurred(const QString& error);

private slots:
    void onNewConnection();
    void onClientDisconnected();
    void onReadyRead();
    void onSocketError(QAbstractSocket::SocketError error);

private:
    QTcpServer* m_server;
    QList<QTcpSocket*> m_clients;

    void removeClient(QTcpSocket* socket);
    QString getClientAddress(QTcpSocket* socket) const;
};

#endif // TCPSERVER_H
