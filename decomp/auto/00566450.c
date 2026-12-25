#include "../types/keys.h"

/* one of the keys set for this action is down */
GAME_FN(0x566450, THISCALL, uint8_t, Keys_IsHeld, (GameKeys *keys, int32_t idx)) {
    if (keys->disabled == 0) {
        uint32_t entry = FIELD(uint32_t, keys, idx * 0x10 + 0x4c);
        uint8_t *list_end = (uint8_t *)keys + (idx + 5) * 0x10;
        if (entry != FIELD(uint32_t, list_end, 0)) {
            do {
                uint32_t handler = FIELD(uint32_t, entry, 4);
                uint32_t obj = FIELD(uint32_t, handler, 0);
                uint32_t arg = FIELD(uint32_t, handler, 4);
                uint32_t vtable = FIELD(uint32_t, obj, 0);
                uint32_t held = CALL_THIS(FIELD(uint32_t, vtable, 8), obj, arg);
                if ((held & 0xff) != 0)
                    return 1;
                entry += 8;
            } while (entry != FIELD(uint32_t, list_end, 0));
        }
    }
    return 0;
}
