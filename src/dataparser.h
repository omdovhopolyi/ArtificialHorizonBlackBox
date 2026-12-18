#ifndef DATAPARSER_H
#define DATAPARSER_H

#include "commands.h"
#include "datapoint.h"
#include <QByteArray>
#include <functional>

namespace ah {

    using ResetCallback = std::function<void()>;
    using PointCallback = std::function<void(const DataPoint&)>;

    class DataParser
    {
    public:
        void HandleBytes(QByteArray byteArray);

        void SetResetCallback(const ResetCallback& callback);
        void SetPointCallback(const PointCallback& callback);

    private:
        bool CheckHeaderAndUpdateBuffer();
        Command ReadCommand(size_t& index);
        float ReadFloat(size_t& index);
        uint32_t ReadUInt32(size_t& index);

        void HandleResetCommand();
        void HandlePointCommand(size_t& index);

    private:
        QByteArray _header;
        QByteArray _buffer;

        ResetCallback _resetCallback;
        PointCallback _pointCallback;
    };
}

#endif // DATAPARSER_H
