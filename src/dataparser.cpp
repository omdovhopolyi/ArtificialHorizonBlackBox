#include "dataparser.h"
#include "telemetrydata.h"
#include <QDebug>

namespace ah {
    static QByteArray Header = { 0xAA, 0x55 };
    static constexpr int PointCommandPacketSize = 15;
    static constexpr int ResetCommandPacketSize = 3;

    void DataParser::HandleBytes(QByteArray byteArray)
    {
        _buffer.append(byteArray);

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
            qDebug() << "[DataParser::HandleBytes] Unknown command";
        }
        }
    }

    void DataParser::SetResetCallback(const ResetCallback& callback)
    {
        _resetCallback = callback;
    }

    void DataParser::SetPointCallback(const PointCallback& callback)
    {
        _pointCallback = callback;
    }

    bool DataParser::CheckHeaderAndUpdateBuffer()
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

    Command DataParser::ReadCommand(size_t &index)
    {
        return static_cast<Command>(_buffer[index++]);
    }

    float DataParser::ReadFloat(size_t &index)
    {
        float value = 0.f;
        uint32_t uint32Value = ReadUInt32(index);
        memcpy(&value, &uint32Value, sizeof(uint32Value));
        return value;
    }

    uint32_t DataParser::ReadUInt32(size_t &index)
    {
        uint32_t value = static_cast<uint8_t>(_buffer[index++]) << 24;
        value |= static_cast<uint8_t>(_buffer[index++]) << 16;
        value |= static_cast<uint8_t>(_buffer[index++]) << 8;
        value |= static_cast<uint8_t>(_buffer[index++]);

        return value;
    }

    void DataParser::HandleResetCommand()
    {
        const bool hasPacket = (_buffer.size() >= ResetCommandPacketSize);
        if (hasPacket) {
            _buffer.remove(0, ResetCommandPacketSize);

            qDebug() << "[DataParser::HandleResetCommand]";

            if (_resetCallback) {
                _resetCallback();
            }
        }
    }

    void DataParser::HandlePointCommand(size_t &index)
    {
        const bool hasPacket = (_buffer.size() >= PointCommandPacketSize);
        if (hasPacket) {
            TelemetryData telemetryData;
            telemetryData.pitch = ReadFloat(index);
            telemetryData.roll = ReadFloat(index);
            telemetryData.timestamp = ReadUInt32(index);

            _buffer.remove(0, PointCommandPacketSize);
            qDebug() << "[DataParser::HandlePointCommand]" << telemetryData.pitch << " " << telemetryData.roll << " " << telemetryData.timestamp;

            DataPoint point;
            point.pitch = -telemetryData.pitch;
            point.roll = telemetryData.roll;
            point.timestamp = telemetryData.timestamp / 1000.f;

            if (_pointCallback) {
                _pointCallback(point);
            }
        }
    }
}
