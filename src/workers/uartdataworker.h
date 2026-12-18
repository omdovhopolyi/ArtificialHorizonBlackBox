#ifndef UARTDATAWORKER_H
#define UARTDATAWORKER_H

#include "basedataworker.h"
#include "../dataparser.h"
#include <QSerialPort>
#include <QSharedPointer>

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

        void InitDataParser();
        void InitSerialPort();
        void CloseSerialPort();

    private:
        QSharedPointer<QSerialPort> _serialPort;
        QString _portId;

        DataParser _dataParser;
    };
}

#endif // UARTDATAWORKER_H
