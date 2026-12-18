#include "uartdataworker.h"
#include <QSerialPortInfo>
#include <QByteArray>
#include <QTextStream>
#include <QDebug>

namespace ah {
    UARTDataWorker::UARTDataWorker(QString port, QObject *parent)
        : BaseDataWorker{ port, parent }
        , _portId(port)
    {}

    UARTDataWorker::~UARTDataWorker()
    {
        CloseSerialPort();
    }

    void UARTDataWorker::OnStart()
    {
        InitDataParser();
        InitSerialPort();
    }

    void UARTDataWorker::CloseConnection()
    {
        CloseSerialPort();
    }

    void UARTDataWorker::OnReadyRead()
    {
        _dataParser.HandleBytes(_serialPort->readAll());
    }

    void UARTDataWorker::InitDataParser()
    {
        _dataParser.SetResetCallback([this]() {
            emit DataReset();
        });

        _dataParser.SetPointCallback([this](const DataPoint& point) {
            emit DataReceived(point);
        });
    }

    void UARTDataWorker::InitSerialPort()
    {
        _serialPort = QSharedPointer<QSerialPort>::create();

        _serialPort->setPortName(_portId);
        _serialPort->setBaudRate(QSerialPort::Baud115200);
        _serialPort->setDataBits(QSerialPort::Data8);
        _serialPort->setParity(QSerialPort::NoParity);
        _serialPort->setStopBits(QSerialPort::OneStop);
        _serialPort->setFlowControl(QSerialPort::NoFlowControl);

        const bool isOpened = _serialPort->open(QIODevice::ReadOnly);
        if (!isOpened) {
            qDebug() << _serialPort->errorString();
            return;
        }

        connect(_serialPort.get(), &QSerialPort::readyRead, this, &UARTDataWorker::OnReadyRead);

        emit ConnectionStateChanged(true);
    }

    void UARTDataWorker::CloseSerialPort()
    {
        if (_serialPort && _serialPort->isOpen()) {
            _serialPort->close();
            emit ConnectionStateChanged(false);
        }
    }
}
