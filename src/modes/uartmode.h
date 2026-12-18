#ifndef UARTMODE_H
#define UARTMODE_H

#include "basemode.h"
#include <QThread>

namespace ah {
    class BaseDataWorker;

    class UARTMode : public BaseMode
    {
        Q_OBJECT
    public:
        explicit UARTMode(QString workerType, QString portId, QObject *parent = nullptr);

        void Start() override;
        void Stop() override;

    signals:
        void CloseConnection();

    private:
        static BaseDataWorker* CreateDataWorker(const QString type, const QString portId);

    private:
        QThread* _thread = nullptr;
        QString _portId;
        QString _workerType = "QSerialPort";
    };
}

#endif // UARTMODE_H
