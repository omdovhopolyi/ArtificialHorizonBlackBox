#include "uartmode.h"
#include "../workers/uartdataworker.h"
#include "../workers/boostasioworker.h"

namespace ah {
    UARTMode::UARTMode(QString portId, QObject *parent)
        : BaseMode{parent}
        , _portId(portId)
    {}

    void UARTMode::Start()
    {
        _thread = new QThread(this);
        //auto worker = new UARTDataWorker(_portId);
        auto worker = new BoostAsioWorker(_portId);
        worker->moveToThread(_thread);

        connect(_thread, &QThread::started, worker, &BaseDataWorker::OnStart);
        connect(_thread, &QThread::finished, worker, &QObject::deleteLater);

        connect(worker, &BaseDataWorker::DataReceived, this, &UARTMode::DataReceived);
        connect(worker, &BaseDataWorker::DataReset, this, &UARTMode::DataReset);

        connect(worker, &BaseDataWorker::ConnectionStateChanged, this, &BaseMode::ConnectionStateChanged);
        connect(this, &UARTMode::CloseConnection, worker, &BaseDataWorker::CloseConnection);

        // auto worker = new BoostAsioWorker(_portId);
        // worker->moveToThread(_thread);
        // connect(_thread, &QThread::started, worker, &BoostAsioWorker::OnStart);
        // connect(_thread, &QThread::finished, worker, &QObject::deleteLater);

        // connect(worker, &BoostAsioWorker::DataReceived, this, &UARTMode::DataReceived);
        // connect(worker, &BoostAsioWorker::DataReset, this, &UARTMode::DataReset);

        // connect(worker, &BoostAsioWorker::ConnectionStateChanged, this, &BaseMode::ConnectionStateChanged);
        // connect(this, &UARTMode::CloseConnection, worker, &BoostAsioWorker::CloseConnection);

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
}
