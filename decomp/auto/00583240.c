#include "../decomp.h"

/* classifies a game state: returns 0/2/3 depending on slot table and flags */
GAME_FN(0x583240, CDECLCALL, uint32_t, CheckState_583240, (uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint8_t *p = (uint8_t *)a1;
    (void)a2;
    if (a3 != 0) {
        return 0;
    }
    if (CALL(Player_CanBanishGrave, (uint32_t)(p[2] & 1)) != 0) {
        uint32_t v;
        if (CALL(Player_HasMark, (uint32_t)(p[2] & 1), 0x60f) != 0) {
            v = CALL(Field_CountMonsters, (uint32_t)(p[2] & 1));
        } else {
            v = CALL(Grave_CountMonsters, (uint32_t)(p[2] & 1));
        }
        if (v != 0) {
            int ebp, ebx;
            for (ebp = 0; ebp < 2; ebp++) {
                uint8_t *edi = (uint8_t *)(Place_Flags + (uint32_t)(ebp & 1) * 0xd44);
                for (ebx = 0; ebx < 5; ebx++, edi += 0x90) {
                    uint32_t si = *(uint16_t *)(edi - 6) & 0xfff;
                    uint8_t al = *edi;
                    if ((al & 2) != 0 && si != 0) {
                        if ((uint16_t)CALL(Card_Level, si) != 0) {
                            uint32_t r = CALL(Card_Level, si) & 0xffff;
                            if ((int32_t)r <= (int32_t)v) {
                                return 2;
                            }
                        }
                    }
                }
            }
        }
    }
    return ((*(uint16_t *)(p + 2) & 0x3000) != 0x1000) ? 3u : 0u;
}
