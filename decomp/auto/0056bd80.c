#include "../decomp.h"

#define BD80_SLOT(p, i) GAME_VAR(uint32_t, ADDR(Place_Card) + ((uint32_t)(p) & 1) * 0xd44 + (uint32_t)(i) * 0x90)
#define BD80_FLAG(p, i) GAME_VAR(uint8_t, ADDR(Place_Flags) + ((uint32_t)(p) & 1) * 0xd44 + (uint32_t)(i) * 0x90)
#define BD80_BITS(v) ((((uint32_t)(v) >> 0xc) & 1) + (((uint32_t)(v) >> 0x18) & 0x7f) * 2)

/* whether the first one may attack the second one */
GAME_FN(0x56bd80, CDECLCALL, uint32_t, Monster_CanFight, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint32_t a = BD80_SLOT(p1, p2) & 0xfff;
    uint32_t b = BD80_SLOT(p3, p4) & 0xfff;
    if (b == 0) {
        return 0;
    }
    if ((int16_t)CALL(Card_Kind, b) == 0x52e
        && CALL(Terrain_Is, 0x14d) != 0
        && (BD80_FLAG(p3, p4) & 2) != 0
        && CALL(Card_IsProhibited, b, BD80_BITS(BD80_SLOT(p3, p4))) == 0) {
        return 0;
    }
    if (CALL(Monster_IgnoresSpells, p1, p2) == 0 && (int32_t)CALL(Field_CountAffected, p3, 0x422) > 0) {
        return CALL(Place_CountAffecting, p3, p4, 0x422);
    }
    if (CALL(Card_IsToon, a) != 0
        && CALL(Card_IsProhibited, a, BD80_BITS(BD80_SLOT(p1, p2))) == 0
        && CALL(Field_HasActiveToon, p3) != 0) {
        if ((BD80_FLAG(p3, p4) & 2) != 0
            && CALL(Card_IsToon, b) != 0
            && CALL(Card_IsProhibited, b, BD80_BITS(BD80_SLOT(p3, p4))) == 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}
