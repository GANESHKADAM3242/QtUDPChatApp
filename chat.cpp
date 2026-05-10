#include "chat.h"

chat::chat(QObject *parent)
    : QObject{parent}
{
    if(!udpSocket.bind(portNo))
    {
        qInfo() << udpSocket.errorString();
        qDebug() << "Bind Error: " << udpSocket.errorString();
    }
    else
    {
        qInfo() << "Stared on: " << udpSocket.localAddress() << "Port: " << udpSocket.localPort();
        connect(&udpSocket, &QUdpSocket::readyRead, this, &chat::readyRead);
    }

}

void chat::command(QString value)
{
    QString msg = name + ": ";
    if(name.isEmpty())
    {
        name = value;
        msg = name + ": Joined group...";
        send(msg);
        return;
    }
}

void chat::send(QString value)
{
    QByteArray data = value.toLatin1();
    QNetworkDatagram datagram(data, QHostAddress::Broadcast, portNo);

    if(!udpSocket.writeDatagram(datagram))
    {
        qInfo() << "Write Error: " << udpSocket.errorString();
    }
    else
    {
        qDebug()<< "Datagram Sent...";
    }

}

void chat::readyRead()
{
    while(udpSocket.hasPendingDatagrams())
    {
        QNetworkDatagram datagram = udpSocket.receiveDatagram();
        qInfo() << datagram.data();
        qDebug()<< datagram.data();
    }

}
