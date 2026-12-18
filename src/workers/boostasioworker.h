#ifndef BOOSTASIOWORKER_H
#define BOOSTASIOWORKER_H

//#include <QObject>
#include "basedataworker.h"
#include <QSerialPort>
#include <QSharedPointer>
//#include "../datapoint.h"
//#include "../commands.h"

#include <asio.hpp>
#include "../dataparser.h"

namespace ah {
    class BoostAsioWorker
        : public BaseDataWorker
    {
        Q_OBJECT
    public:
        explicit BoostAsioWorker(QString port, QObject *parent = nullptr);
        ~BoostAsioWorker();

    public slots:
        void OnStart() override;
        void CloseConnection() override;

    private:
        void AsyncReadSome();

        void CloseSerialPort();

    private:
        QString _portId;
        QByteArray _buffer;

        asio::io_context _context;
        asio::serial_port _serialPort;

        DataParser _dataParser;

        std::thread _ioThread;
    };
}

#endif // BOOSTASIOWORKER_H
