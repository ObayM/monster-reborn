#include "../decomp.h"

/* validates the card/unit attributes and runs the corresponding dispatch sequence */
GAME_FN(0x58e580, CDECLCALL, uint16_t, sub_58e580, (uint8_t *self)) {
    uint8_t *card = self;
    uint32_t r, bit, h, lo, hi;

    r = CALL(Grave_FindCopy,
                   (uint32_t)(FIELD(uint8_t, card, 2) & 1),
                   (uint32_t)((FIELD(uint16_t, card, 4) >> 5) & 0xff));
    if ((int32_t)r < 0)
        return 0;

    bit = FIELD(uint8_t, card, 2) & 1;
    if (CALL(Field_FindFreeSpellZone, bit) == 0xffffffffu)
        return 0;

    if (CALL(Effect_TargetIsThere, card, 0, &self) == 0)
        return 0;

    lo = (uint32_t)(uintptr_t)self & 0xff;
    hi = ((uint32_t)(uintptr_t)self >> 8) & 0xff;

    if (CALL(Effect_IsTarget, card, lo, hi) == 0)
        return 0;

    bit = FIELD(uint8_t, card, 2) & 1;
    h = CALL(Field_FindFreeSpellZone, bit);

    bit = FIELD(uint8_t, card, 2) & 1;
    r = (FIELD(uint16_t, card, 4) >> 5) & 0xff;
    CALL(Event_PutOnField, bit, 0xe, r, bit, h, 1, 0);

    bit = FIELD(uint8_t, card, 2) & 1;
    CALL(Place_LinkEquip, FIELD(uint8_t, card, 2) & 1, bit | ((h & 0xff) << 8), lo | (hi << 8));
    return 0;
}
