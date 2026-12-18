#ifndef UARTDATAWORKER_H
#define UARTDATAWORKER_H

//#include <QObject>
#include "basedataworker.h"
#include <QSerialPort>
#include <QSharedPointer>
//#include "../datapoint.h"
#include "../commands.h"

namespace ah {
    class UARTDataWorker final
        : public BaseDataWorker
    {
        Q_OBJECT
    public:
        explicit UARTDataWorker(QString port, QObject *parent = nullptr);
        ~UARTDataWorker();

    public slots:
        void OnStart() override;
        void CloseConnection() override;

    private slots:
        void OnReadyRead();

    private:
        bool CheckHeaderAndUpdateBuffer();
        Command ReadCommand(size_t& index);
        float ReadFloat(size_t& index);
        uint32_t ReadUInt32(size_t& index);

        void HandleResetCommand();
        void HandlePointCommand(size_t& index);

        void CloseSerialPort();

    private:
        QSharedPointer<QSerialPort> _serialPort;
        QString _portId;
        QByteArray _header;
        QByteArray _buffer;
    };
}

#endif // UARTDATAWORKER_H
