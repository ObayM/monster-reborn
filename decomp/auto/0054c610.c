#include "../decomp.h"

/* Releases and resets the manager object referenced by field 0x1ac; returns -1 if absent. */
GAME_FN(0x54c610, THISCALL, int32_t, Movie_Stop, (void *self)) {
    uint32_t manager;

    if (FIELD(uint32_t, self, 0x1ac) == 0) {
        return -1;
    }

    CALL_THIS(((uint32_t *)FIELD(uint32_t *, self, 0))[5], self);

    manager = FIELD(uint32_t, self, 0x1ac);
    CALL_STD(((uint32_t *)FIELD(uint32_t *, manager, 0))[10], manager, 0, 0);

    manager = FIELD(uint32_t, self, 0x1ac);
    CALL_STD(((uint32_t *)FIELD(uint32_t *, manager, 0))[7], manager, 1);

    FIELD(uint32_t, self, 0x170) = 0;
    return 0;
}
