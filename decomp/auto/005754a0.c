#include "../decomp.h"

/* to defense position only while Light of Intervention is there */
GAME_FN(0x5754a0, CDECLCALL, void, Monster_TurnFaceDownBy, (uint32_t side, int32_t idx, uint32_t param_3)) {
    uint32_t r = CALL(Field_CountActiveBoth, 0x47f);
    uint32_t bits = CALL(Card_Type, param_3);
    int32_t rIsZero = (r == 0);
    uint32_t off;

    if ((uint16_t)bits == 0x16 && CALL(Monster_IgnoresSpells, side, idx) != 0)
        return;

    off = (side & 1) * 0xd44 + (uint32_t)idx * 0x90;

    if (rIsZero) {
        uint16_t w = *(uint16_t *)(ADDR(Place_Flags) + off);
        if (w & 2) {
            if (w & 1) {
                CALL(Place_TurnOver, side, idx, 0, param_3);
                return;
            }
            CALL(Monster_SwitchPositionBy, side, idx, 1, 0, param_3);
            return;
        }
    }

    if ((*(uint8_t *)(ADDR(Place_Flags) + off) & 1) == 0) {
        CALL(Monster_SwitchPositionBy, side, idx, 0, 0, param_3);
    }
}
