#include "../types/std.h"

/* number of devices in the vector, each element 0x14 bytes */
GAME_FN(0x548ba0, THISCALL, int32_t, DeviceVector_Count, (Vector *self)) {
    if (self->first == NULL) {
        return 0;
    }
    return (int32_t)(self->last - self->first) / 0x14;
}
