#include "../types/duel.h"

/* Beast of Gilfer: comes back from the graveyard as an equip card on the monster it names */
GAME_FN(0x58e580, CDECLCALL, uint16_t, Run_BeastOfGilfer, (Effect *effect)) {
    Effect *card = effect;
    uint32_t r, bit, zone, lo, hi;

    r = CALL(Grave_FindCopy, FIELD(uint8_t, card, 2) & 1, (FIELD(uint16_t, card, 4) >> 5) & 0xff);
    if ((int32_t)r < 0)
        return 0;

    bit = FIELD(uint8_t, card, 2) & 1;
    if (CALL(Field_FindFreeSpellZone, bit) == 0xffffffffu)
        return 0;

    /* the spot of target 0 comes back in effect */
    if (CALL(Effect_TargetIsThere, card, 0, &effect) == 0)
        return 0;
    lo = (uint32_t)(uintptr_t)effect & 0xff;
    hi = ((uint32_t)(uintptr_t)effect >> 8) & 0xff;

    if (CALL(Effect_IsTarget, card, lo, hi) == 0)
        return 0;

    bit = FIELD(uint8_t, card, 2) & 1;
    zone = CALL(Field_FindFreeSpellZone, bit);

    bit = FIELD(uint8_t, card, 2) & 1;
    r = (FIELD(uint16_t, card, 4) >> 5) & 0xff;
    CALL(Event_PutOnField, bit, PLACE_GRAVE, r, bit, zone, 1, 0);

    bit = FIELD(uint8_t, card, 2) & 1;
    CALL(Place_LinkEquip, FIELD(uint8_t, card, 2) & 1, bit | ((zone & 0xff) << 8), lo | (hi << 8));
    return 0;
}
