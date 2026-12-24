#include "../decomp.h"

/* returns 1 if every active entry's object has its 0x2c field zero */
GAME_FN(0x440260, THISCALL, uint32_t, CheckEntriesState_440260, (uint8_t *self)) {
    int32_t count = (int32_t)FIELD(uint32_t, self, 0xe8);
    if (count > 0) {
        uint8_t *entry = (uint8_t *)(FIELD(uint32_t, self, 0xf8) + 4);
        int32_t i = 0;
        do {
            uint8_t *obj = (uint8_t *)FIELD(uint32_t, entry, 0);
            if (FIELD(uint32_t, obj, 0x2c) != 0) {
                return 0;
            }
            i++;
            entry += 0x10;
        } while (i < count);
    }
    return 1;
}
