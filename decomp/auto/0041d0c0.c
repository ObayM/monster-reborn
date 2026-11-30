#include "../decomp.h"

/* returns 1 if any child object on either side reports true from its vtable[1] check, else 0 */
GAME_FN(0x41d0c0, THISCALL, uint32_t, sub_41d0c0, (uint8_t *self)) {
    int side;
    for (side = 0; side < 2; side++) {
        int i;
        int32_t n;
        for (i = 0; i < 0x10; i++) {
            uint32_t obj = FIELD(uint32_t, self, 0x14 + i * 0x10);
            if (obj != 0) {
                uint32_t fn = FIELD(uint32_t, (uint8_t *)obj, 0) + 4;
                if ((uint8_t)CALL_THIS(GAME_VAR(uint32_t, fn), (void *)obj) != 0)
                    return 1;
            }
        }
        for (i = 0; i <= 4; i++) {
            uint32_t obj = FIELD(uint32_t, self, 0x114 + i * 0x10);
            if (obj != 0) {
                uint32_t fn = FIELD(uint32_t, (uint8_t *)obj, 0) + 4;
                if ((uint8_t)CALL_THIS(GAME_VAR(uint32_t, fn), (void *)obj) != 0)
                    return 1;
            }
        }
        if (FIELD(uint32_t, self, 4) == 0)
            n = 0;
        else
            n = ((int32_t)(FIELD(uint32_t, self, 8) - FIELD(uint32_t, self, 4))) >> 4;
        n = n - 1;
        {
            int32_t off = n * 0x10;
            while (n >= 0) {
                uint32_t base = FIELD(uint32_t, self, 4);
                uint32_t obj = FIELD(uint32_t, (uint8_t *)base, off + 4);
                uint32_t fn = FIELD(uint32_t, (uint8_t *)obj, 0) + 4;
                if ((uint8_t)CALL_THIS(GAME_VAR(uint32_t, fn), (void *)obj) != 0)
                    return 1;
                n--;
                off -= 0x10;
            }
        }
        self += 0x460;
    }
    return 0;
}
