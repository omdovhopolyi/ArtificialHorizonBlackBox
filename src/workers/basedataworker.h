#ifndef BASEDATAWORKER_H
#define BASEDATAWORKER_H

#include <QObject>
#include "../datapoint.h"

namespace ah {
    class BaseDataWorker : public QObject
    {
        Q_OBJECT
    public:
        explicit BaseDataWorker(QString port, QObject *parent = nullptr) {};
        virtual ~BaseDataWorker() = default;

    signals:
        void DataReceived(DataPoint point);
        void DataReset();
        void ConnectionStateChanged(bool isOpen);

    public slots:
        virtual void OnStart() = 0;
        virtual void CloseConnection() = 0;
    };
}

#endif // BASEDATAWORKER_H
