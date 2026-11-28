#ifndef UARTDATAWORKER_H
#define UARTDATAWORKER_H

#include <QObject>
#include <QSerialPort>
#include <QSharedPointer>
#include "../datapoint.h"

struct TelemetryData {
    float pitch = 0.f;
    float roll = 0.f;
    uint32_t timestamp = 0L;
};

namespace ah {
    enum class Command : uint8_t
    {
        Point = 0x01,
        Reset = 0x02
    };

    class UARTDataWorker : public QObject
    {
        Q_OBJECT
    public:
        explicit UARTDataWorker(QString port, QObject *parent = nullptr);
        ~UARTDataWorker();

    signals:
        void DataReceived(DataPoint point);
        void DataReset();
        void ConnectionStateChanged(bool isOpen);

    public slots:
        void OnStart();
        void CloseConnection();

    private slots:
        void OnReadyRead();

    private:
        bool CheckHeaderAndUpdateBuffer();
        Command ReadCommand(size_t& index);
        float ReadFloat(size_t& index);
        uint32_t ReadUInt32(size_t& index);

        void HandleResetCommand();
        void HandlePointCommand(size_t& index);

    private:
        QSharedPointer<QSerialPort> _serialPort;
        QString _portId;
        QByteArray _header;
        QByteArray _buffer;
    };
}

#endif // UARTDATAWORKER_H
