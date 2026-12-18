#include "uartdataworker.h"
#include "../telemetrydata.h"
#include <QSerialPortInfo>
#include <QByteArray>
#include <QTextStream>
#include <QDebug>

namespace ah {
    static constexpr int PointCommandPacketSize = 15;
    static constexpr int ResetCommandPacketSize = 3;

    UARTDataWorker::UARTDataWorker(QString port, QObject *parent)
        : BaseDataWorker{ port, parent }
        , _portId(port)
    {
        _header.append(0xAA);
        _header.append(0x55);
    }

    UARTDataWorker::~UARTDataWorker()
    {
        CloseSerialPort();
    }

    void UARTDataWorker::OnStart()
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

    void UARTDataWorker::CloseConnection()
    {
        CloseSerialPort();
    }

    void UARTDataWorker::OnReadyRead()
    {
        _buffer.append(_serialPort->readAll());

        const bool hasPacket = CheckHeaderAndUpdateBuffer();
        if (!hasPacket) {
            return;
        }

        size_t index = 2; // Reading data after header

        const Command command = ReadCommand(index);

        switch (command) {
        case Command::Reset: {
            HandleResetCommand();
            break;
        }
        case Command::Point: {
            HandlePointCommand(index);
            break;
        }
        default: {
            _buffer.clear();
            qDebug() << "[UARTDataWorker::OnReadyRead] Unknown command";
        }
        }
    }

    bool UARTDataWorker::CheckHeaderAndUpdateBuffer()
    {
        const auto headerIndex = _buffer.indexOf(_header);

        if (headerIndex == -1) {
            const bool isLastByteHeader = (!_buffer.isEmpty() && _buffer.back() == static_cast<char>(0xAA));
            if (isLastByteHeader) {
                _buffer.remove(0, _buffer.size() - 1);
            }
            return false;
        }

        if (headerIndex != 0) {
            _buffer.remove(0, headerIndex);
        }

        return true;
    }

    Command UARTDataWorker::ReadCommand(size_t& index)
    {
        return static_cast<Command>(_buffer[index++]);
    }

    float UARTDataWorker::ReadFloat(size_t& index)
    {
        float value = 0.f;
        uint32_t uint32Value = ReadUInt32(index);
        memcpy(&value, &uint32Value, sizeof(uint32Value));
        return value;
    }

    uint32_t UARTDataWorker::ReadUInt32(size_t& index)
    {
        uint32_t value = static_cast<uint8_t>(_buffer[index++]) << 24;
        value |= static_cast<uint8_t>(_buffer[index++]) << 16;
        value |= static_cast<uint8_t>(_buffer[index++]) << 8;
        value |= static_cast<uint8_t>(_buffer[index++]);

        return value;
    }

    void UARTDataWorker::HandleResetCommand()
    {
        const bool hasPacket = (_buffer.size() >= ResetCommandPacketSize);
        if (hasPacket) {
            _buffer.remove(0, ResetCommandPacketSize);

            qDebug() << "[UARTDataWorker::HandleResetCommand]";

            emit DataReset();
        }
    }

    void UARTDataWorker::HandlePointCommand(size_t& index)
    {
        const bool hasPacket = (_buffer.size() >= PointCommandPacketSize);
        if (hasPacket) {
            TelemetryData telemetryData;
            telemetryData.pitch = ReadFloat(index);
            telemetryData.roll = ReadFloat(index);
            telemetryData.timestamp = ReadUInt32(index);

            _buffer.remove(0, PointCommandPacketSize);
            //qDebug() << "[UARTDataWorker::HandlePointCommand]" << telemetryData.pitch << " " << telemetryData.roll << " " << telemetryData.timestamp;

            DataPoint point;
            point.pitch = -telemetryData.pitch;
            point.roll = telemetryData.roll;
            point.timestamp = telemetryData.timestamp / 1000.f;

            emit DataReceived(point);
        }
    }

    void UARTDataWorker::CloseSerialPort()
    {
        if (_serialPort && _serialPort->isOpen()) {
            _serialPort->close();
            emit ConnectionStateChanged(false);
        }
    }
}
