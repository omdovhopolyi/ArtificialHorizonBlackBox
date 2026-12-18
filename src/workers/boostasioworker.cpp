#include "boostasioworker.h"
#include <QByteArray>
#include <QTextStream>
#include <QDebug>

namespace ah {

    BoostAsioWorker::BoostAsioWorker(QString port, QObject *parent)
        : BaseDataWorker{ port, parent }
        , _portId(port)
        , _serialPort(_context)
    {
#ifdef __linux__
        _portId = "/dev/" + _portId;
#endif
    }

    BoostAsioWorker::~BoostAsioWorker()
    {
        CloseSerialPort();
    }

    void BoostAsioWorker::OnStart()
    {
        asio::error_code error;

        _serialPort.open(_portId.toStdString(), error);
        if (!_serialPort.is_open()) {
            qDebug() << "[BoostAsioWorker::OnStart] Cannot open serial port, Error:" << error.message().c_str() << " " << _portId;
            return;
        }

        _serialPort.set_option(asio::serial_port_base::baud_rate(115200));
        _serialPort.set_option(asio::serial_port_base::character_size(8));
        _serialPort.set_option(asio::serial_port_base::parity(asio::serial_port_base::parity::none));
        _serialPort.set_option(asio::serial_port_base::stop_bits(asio::serial_port_base::stop_bits::one));
        _serialPort.set_option(asio::serial_port_base::flow_control(asio::serial_port_base::flow_control::none));

        _buffer.clear();
        _buffer.resize(256);

        _dataParser.SetResetCallback([this](){
            emit DataReset();
        });

        _dataParser.SetPointCallback([this](const DataPoint& point) {
            emit DataReceived(point);
        });

        AsyncReadSome();

        _ioThread = std::thread([this]() {
            _context.run();
        });

        //_context.run();

        emit ConnectionStateChanged(true);
    }

    void BoostAsioWorker::CloseConnection()
    {
        CloseSerialPort();
    }

    void BoostAsioWorker::AsyncReadSome()
    {
        _serialPort.async_read_some(
            asio::buffer(_buffer.data(), _buffer.size()),
            [this](asio::error_code errorCode, std::size_t bytesAmount) {
                if (!errorCode) {
                    _dataParser.HandleBytes(_buffer.first(bytesAmount));
                    AsyncReadSome();
                }
                else {
                    qDebug() << "[BoostAsioWorker::OnStart] async read error " << errorCode.message().c_str();
                }
            });
    }

    void BoostAsioWorker::CloseSerialPort()
    {
        if (_serialPort.is_open()) {
            _serialPort.cancel();
            _serialPort.close();
            emit ConnectionStateChanged(false);
        }

        if (_ioThread.joinable()) {
            _ioThread.join();
        }
    }
}
