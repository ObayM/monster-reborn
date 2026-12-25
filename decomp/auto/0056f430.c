#include "../decomp.h"

/* the player whose field spell changes this monster, -1 if none */
GAME_FN(0x56f430, CDECLCALL, uint32_t, Monster_FindFieldSpell, (uint32_t a, int32_t b)) {
    uint32_t off = (uint32_t)b * 0x90 + (a & 1) * 0xd44;
    uint32_t v1, v2, i;

    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + off) & 0xfff) == 0)
        return 0xffffffff;

    v1 = CALL(Monster_Race, a, (uint32_t)b) & 0xffff;
    v2 = CALL(Monster_Attribute, a, (uint32_t)b) & 0xffff;

    if (b >= 5)
        return 0xffffffff;
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + off) & 2) == 0)
        return 0xffffffff;
    if (CALL(Monster_IgnoresSpells, a, (uint32_t)b) != 0)
        return 0xffffffff;

    for (i = 0; (int32_t)i < 2; i++) {
        uint32_t o = (i & 1) * 0xd44;
        uint32_t c = GAME_VAR(uint16_t, ADDR(FieldPlace_Card) + o) & 0xfff;
        uint32_t id;
        if ((uint16_t)c == 0) continue;
        if (GAME_VAR(uint8_t, ADDR(FieldPlace_State) + o) & 0x20) continue;
        if ((GAME_VAR(uint8_t, ADDR(FieldPlace_Flags) + o) & 2) == 0) continue;

        id = CALL(Card_Kind, c) & 0xffff;
        if ((int32_t)id > 0x42d) {
            if ((int32_t)id < 0x465 || (int32_t)id > 0x46a) continue;
            if (v2 == 0 || (int32_t)v2 >= 7) continue;
            {
                uint32_t id2 = CALL(Card_Kind, c) & 0xffff;
                uint32_t idx = v2 + id2 * 8 - 0x2328;
                if (GAME_VAR(uint16_t, 0x5dcf38 + idx * 2) != 0)
                    return i;
            }
        } else if (id == 0x42d) {
            if (GAME_VAR(uint8_t, ADDR(Place_Flags) + off) & 1)
                return i;
        } else {
            if ((int32_t)id < 0x149 || (int32_t)id > 0x14e) continue;
            if (v1 == 0 || (int32_t)v1 >= 0x15) continue;
            {
                uint32_t id2 = CALL(Card_Kind, c) & 0xffff;
                uint32_t idx = v1 + (id2 - 0x149) * 24;
                if (GAME_VAR(uint16_t, 0x5dce18 + idx * 2) != 0)
                    return i;
            }
        }
    }
    return 0xffffffff;
}
