#include "../decomp.h"

/* scans a player's list of entries, returning a flag/value picked from the last matching entry */
GAME_FN(0x56c210, CDECLCALL, uint32_t, sub_56c210, (uint32_t a, uint32_t b)) {
    uint32_t *pp = (uint32_t *)CALL(Card_At, a, 0, b);
    uint32_t side = a & 1;
    uint32_t off = b * 0x90 + side * 0xd44;
    uint32_t res = ((*pp >> 12) & 1) ^ (GAME_VAR(uint32_t, Place_State + off) & 1);
    uint32_t flag = CALL(Monster_IgnoresSpells, a, b);
    int32_t i = 0;
    if (GAME_VAR(uint16_t, Place_LinkCount + off) != 0) {
        uint32_t p = Place_LinkKind + off;
        do {
            uint32_t bx = GAME_VAR(uint16_t, p - 0x40);
            uint8_t b1 = GAME_VAR(uint8_t, p + 1);
            uint32_t kind = GAME_VAR(uint8_t, p) & 0xf;
            uint32_t lo = bx & 0xff;
            uint32_t hi = (bx >> 8) & 0xff;
            if (kind == 1) {
                uint32_t s = lo & 1;
                uint32_t o2 = hi * 0x90 + s * 0xd44;
                if ((GAME_VAR(uint32_t, Place_Card + o2) & 0xfff) != 0
                    && (GAME_VAR(uint8_t, Place_Flags + o2) & 2) != 0
                    && (GAME_VAR(uint8_t, Place_State + o2) & 0x20) == 0) {
                    uint32_t g = GAME_VAR(uint32_t, Duel_Flags);
                    if ((g & 0x10000) == 0 && (g & 0x10) == 0) {
                        if (flag != 0) {
                            uint32_t v = GAME_VAR(uint16_t, Place_Card + o2) & 0xfff;
                            if ((uint16_t)CALL(Card_Type, v) != 0x15)
                                goto next;
                        }
                        {
                            uint32_t v = GAME_VAR(uint16_t, Place_Card + o2) & 0xfff;
                            uint32_t id = CALL(Card_Kind, v) & 0xffff;
                            if (id == 0x42c || id == 0x5ea) {
                                res = lo;
                            } else if (id == 0x4ea) {
                                res = GAME_VAR(uint16_t, Place_Value + o2);
                            }
                        }
                    }
                }
            } else if (kind == 3 || kind == 0xd) {
                if (flag != 0) {
                    if ((uint16_t)CALL(Card_Type, bx) == 0x16)
                        goto next;
                }
                if (CALL(Card_IsSpecial_567620, bx, 0xffffffff) != 0) {
                    if (CALL(Field_CountFaceUpBoth, 0x5fa) != 0)
                        goto next;
                }
                {
                    uint32_t id = CALL(Card_Kind, bx) & 0xffff;
                    if (id == 0x42c || id == 0x3de || id == 0x228 || id == 0x280 ||
                        id == 0x403 || id == 0x4ea || id == 0x4bd || id == 0x4e7 ||
                        id == 0x5ea) {
                        res = b1 & 1;
                    }
                }
            }
        next:
            i++;
            p += 2;
        } while (i < (int32_t)GAME_VAR(uint16_t, Place_LinkCount + off));
    }
    return res;
}
