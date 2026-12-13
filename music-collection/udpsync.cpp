// udpsync.cpp
#include "udpsync.h"
#include <QNetworkDatagram>

UdpSync::UdpSync(QObject* parent) : QObject(parent), m_socket(nullptr), m_port(45454) {}

bool UdpSync::start(quint16 port) {
    m_port = port;
    m_socket = new QUdpSocket(this);
    if (!m_socket->bind(QHostAddress::AnyIPv4, m_port, QUdpSocket::ShareAddress)) {
        emit errorOccurred("Порт " + QString::number(m_port) + " занят");
        return false;
    }
    connect(m_socket, &QUdpSocket::readyRead, this, &UdpSync::onReadyRead);
    return true;
}

void UdpSync::sendBroadcast(const QString& text) {
    if (!m_socket) return;
    m_socket->writeDatagram(text.toUtf8(), QHostAddress::Broadcast, m_port);
}

void UdpSync::sendTo(const QHostAddress& addr, const QString& text) {
    if (!m_socket) return;
    m_socket->writeDatagram(text.toUtf8(), addr, m_port);
}

void UdpSync::onReadyRead() {
    while (m_socket->hasPendingDatagrams()) {
        QNetworkDatagram dg = m_socket->receiveDatagram();
        emit messageReceived(QString::fromUtf8(dg.data()), dg.senderAddress());
    }
}