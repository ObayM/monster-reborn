#include "../decomp.h"

/* checks two radar/entry table slots and updates the corresponding object when valid */
GAME_FN(0x58cc00, CDECLCALL, uint32_t, sub_58cc00, (uint32_t param_1)) {
    uint32_t result = 0;
    uint32_t i;

    for (i = 0; i < 2; i++) {
        uint32_t index = ((GAME_VAR(uint8_t, Duel_Phase) & 1) ^ i) << 4;
        uint16_t entry = *(uint16_t *)(Battle_Fighters + index);

        if (entry & 0x10) {
            result = CALL(DestroyFighter_578250, param_1, i, 0);
        } else {
            uint32_t bit = entry & 1;
            uint32_t kind = (entry >> 1) & 7;
            uint32_t id = (uint32_t)entry >> 8;
            uint32_t value = *(uint32_t *)(Place_Card + kind * 0x90 + bit * 0xd44);

            if ((((value >> 24) & 0x7f) * 2 + ((value >> 12) & 1)) == id) {
                result = CALL(Place_BanishBy, param_1, bit, kind, 0);
            } else {
                result = id;
            }
        }
    }

    return result & 0xffff0000;
}
