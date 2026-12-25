#include "../decomp.h"

/* clears the 0xc field of every registered entry's object that matches the given value, under the lock */
GAME_FN(0x4945d0, CDECLCALL, uint32_t, ThreadTable_ClearThreadObject, (uint32_t value)) {
    WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, (void *)0x5f34a8);
    uint32_t *p = GAME_VAR(uint32_t *, ADDR(ThreadTable_First));
    if (p != GAME_VAR(uint32_t *, ADDR(ThreadTable_Last))) {
        do {
            uint8_t *obj = (uint8_t *)p[1];
            if (FIELD(uint32_t, obj, 0xc) == value) {
                FIELD(uint32_t, obj, 0xc) = 0;
            }
            p += 2;
        } while (p != GAME_VAR(uint32_t *, ADDR(ThreadTable_Last)));
    }
    return CALL(Lockable_Leave, (void *)0x5f34a8);
}
