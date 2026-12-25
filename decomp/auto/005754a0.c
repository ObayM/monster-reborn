#include "../types/duel.h"

/* to defense position only while Light of Intervention is there */
GAME_FN(0x5754a0, CDECLCALL, void, Monster_TurnFaceDownBy, (uint32_t side, int32_t index, uint32_t kind)) {
    uint32_t lights = CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION);
    uint32_t type = CALL(Card_Type, kind);
    int32_t no_lights = (lights == 0);
    uint32_t offset;

    if ((uint16_t)type == TYPE_SPELL && CALL(Monster_IgnoresSpells, side, index) != 0)
        return;

    offset = (side & 1) * 0xd44 + (uint32_t)index * 0x90;

    if (no_lights) {
        uint16_t flags = *(uint16_t *)(ADDR(Place_Flags) + offset);
        if (flags & 2) {
            if (flags & 1) {
                CALL(Place_TurnOver, side, index, 0, kind);
                return;
            }
            CALL(Monster_SwitchPositionBy, side, index, 1, 0, kind);
            return;
        }
    }

    if ((*(uint8_t *)(ADDR(Place_Flags) + offset) & 1) == 0) {
        CALL(Monster_SwitchPositionBy, side, index, 0, 0, kind);
    }
}
