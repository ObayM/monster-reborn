#include "../decomp.h"

/* clears the 0xc field of every registered entry's object that matches the given value, under the lock */
GAME_FN(0x4945d0, CDECLCALL, uint32_t, sub_4945d0, (uint32_t value)) {
    CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    CALL(CriticalSection_Enter, (void *)0x5f34a8);
    uint32_t *p = GAME_VAR(uint32_t *, 0x5f34cc);
    if (p != GAME_VAR(uint32_t *, 0x5f34d0)) {
        do {
            uint8_t *obj = (uint8_t *)p[1];
            if (FIELD(uint32_t, obj, 0xc) == value) {
                FIELD(uint32_t, obj, 0xc) = 0;
            }
            p += 2;
        } while (p != GAME_VAR(uint32_t *, 0x5f34d0));
    }
    return CALL(CriticalSection_Leave, (void *)0x5f34a8);
}
