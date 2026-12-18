#include "appconfig.h"
#include <QApplication>
#include <QFile>

namespace ah {
    AppConfig::AppConfig()
        : _settings(":/config/assets/config.ini", QSettings::IniFormat)
    {}

    int AppConfig::GetTimerDelay() const
    {
        return _settings.value("TimerDelay").toInt();
    }

    int AppConfig::GetTimeRange() const
    {
        return _settings.value("TimeRange").toInt();
    }

    int AppConfig::GetValueMin() const
    {
        return _settings.value("ValueMin").toInt();
    }

    int AppConfig::GetValueMax() const
    {
        return _settings.value("ValueMax").toInt();
    }

    int AppConfig::PixelsPer10Degrees() const
    {
        return _settings.value("PixelsPer10Degrees").toInt();
    }

    float AppConfig::GetMaxPitch() const
    {
        return _settings.value("MaxPitch").toFloat();
    }

    QString AppConfig::GetHorizonBackgroundDynamic() const
    {
        return _settings.value("HorizonBackgroundDynamic").toString();
    }

    QString AppConfig::GetHorizonTarget() const
    {
        return _settings.value("HorizonTarget").toString();
    }

    QString AppConfig::GetPitchSeriesName() const
    {
        return _settings.value("PitchSeriesName").toString();
    }

    QString AppConfig::GetRollSeriesName() const
    {
        return _settings.value("RollSeriesName").toString();
    }

    QString AppConfig::GetTimeAxisName() const
    {
        return _settings.value("TimeAxisName").toString();
    }

    QString AppConfig::GetValueAxisName() const
    {
        return _settings.value("ValueAxisName").toString();
    }

    int AppConfig::GetRunModeTimerDelay() const
    {
        return _settings.value("RunModeTimeDelay").toInt();
    }

    int AppConfig::GetRunModePageSize() const
    {
        return _settings.value("RunModePageSize").toInt();
    }

    QString AppConfig::GetUARTWorkerType() const
    {
        return _settings.value("UARTWorkerType").toString();
    }
}
