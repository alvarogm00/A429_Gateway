#include "tcpserver.h"
#include <QJsonDocument>
#include <QDebug>

TCPServer::TCPServer(QObject *parent)
    : QObject{parent}, m_server(new QTcpServer(this))
{
    connect(m_server, &QTcpServer::newConnection, this, &TCPServer::onNewConnection);
}

TCPServer::~TCPServer() {
    stop();
}

bool TCPServer::start(quint16 port) {
    if (m_server->listen(QHostAddress::Any, port))
    {
        qDebug() << "TCP Server started on port" << port;
        qDebug() << "Waiting for client connections...";
        emit serverStarted(port);
        return true;
    }
    else
    {
        QString error = m_server->errorString();
        qCritical() << "Failed to start TCP Server:" << error;
        emit errorOccurred(error);
        return false;
    }
}

void TCPServer::stop()
{
    for (QTcpSocket* client : m_clients)
    {
        client->disconnectFromHost();
        if (client->state() != QAbstractSocket::UnconnectedState)
        {
            client->waitForDisconnected(1000);  // Wait up to 1 second
        }
        client->deleteLater();
    }
    m_clients.clear();

    m_server->close();
    qDebug() << "TCP Server stopped";
    emit serverStopped();
}

void TCPServer::broadcastData(const QJsonObject& data) {
    if (m_clients.isEmpty())
    {
        return;
    }

    QJsonDocument doc(data);
    QByteArray message = doc.toJson(QJsonDocument::Compact);
    message.append(MESSAGE_DELIMITER);

        for (QTcpSocket* client : m_clients)
    {
        if (client->state() == QAbstractSocket::ConnectedState)
        {
            qint64 written = client->write(message);
            if (written == -1)
            {
                qWarning() << "Failed to write to client:" << getClientAddress(client);
            }
            client->flush();
        }
    }
}

int TCPServer::clientCount() const
{
    return m_clients.count();
}

void TCPServer::onNewConnection()
{
    while (m_server->hasPendingConnections())
    {
        QTcpSocket* client = m_server->nextPendingConnection();
        m_clients.append(client);

        connect(client, &QTcpSocket::disconnected, this, &TCPServer::onClientDisconnected);
        connect(client, &QTcpSocket::readyRead, this, &TCPServer::onReadyRead);
        connect(client, &QTcpSocket::errorOccurred, this, &TCPServer::onSocketError);

        QString address = getClientAddress(client);
        qDebug() << "Client connected:" << address << "| Total clients:" << m_clients.count();
        emit clientConnected(address);
    }
}

void TCPServer::onClientDisconnected()
{
    QTcpSocket* client = qobject_cast<QTcpSocket*>(sender());
    if (client)
    {
        QString address = getClientAddress(client);
        qDebug() << "Client disconnected:" << address << "| Remaining clients:" << (m_clients.count() - 1);
        emit clientDisconnected(address);
        removeClient(client);
    }
}

void TCPServer::onReadyRead()
{
    QTcpSocket* client = qobject_cast<QTcpSocket*>(sender());
    if (client)
    {
        QByteArray data = client->readAll();
        qDebug() << "Received from client" << getClientAddress(client) << ":" << data;
    }
}

void TCPServer::onSocketError(QAbstractSocket::SocketError error)
{
    QTcpSocket* client = qobject_cast<QTcpSocket*>(sender());
    if (client) {
        QString errorStr = client->errorString();
        qWarning() << "Socket error for client" << getClientAddress(client) << ":" << errorStr << "(code:" << error << ")";
        emit errorOccurred(errorStr);
    }
}

void TCPServer::removeClient(QTcpSocket* socket)
{
    m_clients.removeAll(socket);
    socket->deleteLater();
}

QString TCPServer::getClientAddress(QTcpSocket* socket) const
{
    if (!socket)
    {
        return "Unknown";
    }

    return QString("%1:%2").arg(socket->peerAddress().toString()).arg(socket->peerPort());
}
