#include "uartmode.h"
#include "../workers/uartdataworker.h"
#include "../workers/boostasioworker.h"
#include <QDebug>

namespace ah {
    UARTMode::UARTMode(QString workerType, QString portId, QObject *parent)
        : BaseMode{parent}
        , _portId(portId)
        , _workerType(workerType)
    {}

    void UARTMode::Start()
    {
        _thread = new QThread(this);
        auto worker = CreateDataWorker(_workerType, _portId);
        worker->moveToThread(_thread);

        connect(_thread, &QThread::started, worker, &BaseDataWorker::OnStart);
        connect(_thread, &QThread::finished, worker, &QObject::deleteLater);

        connect(worker, &BaseDataWorker::DataReceived, this, &UARTMode::DataReceived);
        connect(worker, &BaseDataWorker::DataReset, this, &UARTMode::DataReset);

        connect(worker, &BaseDataWorker::ConnectionStateChanged, this, &BaseMode::ConnectionStateChanged);
        connect(this, &UARTMode::CloseConnection, worker, &BaseDataWorker::CloseConnection);

        _thread->start();
    }

    void UARTMode::Stop()
    {
        emit CloseConnection();

        if (_thread) {
            _thread->exit();
            _thread->wait();
        }
    }

    BaseDataWorker* UARTMode::CreateDataWorker(const QString type, const QString portId)
    {
        if (type == "QSerialPort") {
            return new UARTDataWorker(portId);
        }
        if (type == "Asio") {
            return new BoostAsioWorker(portId);
        }
        qDebug() << "[UARTMode::CreateDataWorker] unknown uart worker type";
        return nullptr;
    }
}
