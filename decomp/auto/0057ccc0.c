#include "../decomp.h"

/* checks a tile/event record and posts a flag when the matching slot is found */
GAME_FN(0x57ccc0, CDECLCALL, uint32_t, sub_57ccc0, (uint8_t *param)) {
    uint32_t flags = FIELD(uint16_t, param, 2);

    if ((flags & 0x3000u) == 0x2000u) {
        uint32_t side = FIELD(uint16_t, param, 2) & 1u;
        uint32_t field = (FIELD(uint16_t, param, 4) >> 5) & 0xffu;
        int32_t found = (int32_t)CALL(Hand_FindSerial, side, field);

        if (found >= 0) {
            uint32_t idx = side + (uint32_t)found + side * 0x350u;
            uint32_t key = Player_Hand + idx * 4u;
            uint32_t slot = CALL(Hand_IsParasite, side, key);

            if (slot != 0) {
                uint32_t sideAgain = FIELD(uint16_t, param, 2) & 1u;
                CALL(Event_PostFlag, sideAgain, 0xbu, slot - 1u);
            }
        }
    }
    return 1;
}
