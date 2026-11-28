#ifndef MAINCONTROLLER_H
#define MAINCONTROLLER_H

#include <QObject>
#include <QSharedPointer>
#include <QThread>

#include "Modes/basemode.h"

namespace ah {
    class AppConfig;

    class MainController
        : public QObject
    {
        Q_OBJECT

    public:
        explicit MainController(QObject *parent = nullptr);

        void Init(const AppConfig* config);

    signals:
        void DataReceived(DataPoint dataPoint);
        void DataReset();
        void ConnectionStateChanged(bool state);

    public slots:
        void BeforeAppClosed();

        void StartSession(QString portId);
        void StopSession();
        void RunSession(QString filename);

    private:
        void InitSessionMode(QString portId);
        void InitRunMode(QString filename);
        void StopSaveThread();
        void StopCurrentMode();

    private:
        QSharedPointer<BaseMode> _mode;
        QSharedPointer<QThread> _saveThread;
        const AppConfig* _config = nullptr;
    };
}

#endif // MAINCONTROLLER_H
