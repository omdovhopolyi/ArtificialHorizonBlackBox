#ifndef COMMANDS_H
#define COMMANDS_H

#include <stdint.h>

namespace ah {
    enum class Command : uint8_t {
        Point = 0x01,
        Reset = 0x02
    };
}

#endif // COMMANDS_H
