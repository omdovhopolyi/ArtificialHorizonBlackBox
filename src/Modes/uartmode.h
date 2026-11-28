#ifndef UARTMODE_H
#define UARTMODE_H

#include "basemode.h"
#include <QThread>

namespace ah {
    class UARTMode : public BaseMode
    {
        Q_OBJECT
    public:
        explicit UARTMode(QString portId, QObject *parent = nullptr);

        void Start() override;
        void Stop() override;

    signals:
        void CloseConnection();

    private:
        QThread* _thread = nullptr;
        QString _portId;
    };
}

#endif // UARTMODE_H
