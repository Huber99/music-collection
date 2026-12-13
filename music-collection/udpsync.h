// udpsync.h
#pragma once
#include <QObject>
#include <QUdpSocket>
#include <QHostAddress>

class UdpSync : public QObject {
    Q_OBJECT
public:
    explicit UdpSync(QObject* parent = nullptr);
    bool start(quint16 port = 45454);
    void sendBroadcast(const QString& text);
    void sendTo(const QHostAddress& addr, const QString& text);
signals:
    void messageReceived(const QString& text, const QHostAddress& from);
    void errorOccurred(const QString& msg);
private slots:
    void onReadyRead();
private:
    QUdpSocket* m_socket;
    quint16 m_port;
};