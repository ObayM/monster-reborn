#include "../decomp.h"

/* Scans the field for effects that override an effect value for slot (param_1, param_2), returning the chosen value */
GAME_FN(0x56f6f0, CDECLCALL, uint32_t, sub_56f6f0, (uint32_t param_1, int32_t param_2, uint32_t param_3)) {
    uint8_t *base = (uint8_t *)Place_Card;
    uint32_t p = param_1 & 1;
    uint32_t local_10 = 0;
    int32_t off = param_2 * 0x90 + (int32_t)p * 0xd44;
    uint32_t w = FIELD(uint16_t, base, off) & 0xfff;
    int32_t iVar7 = (int32_t)CALL(Monster_IgnoresSpells, param_1, param_2);
    uint32_t result;
    if ((uint16_t)w == 0) {
        return 0;
    }
    result = CALL(Card_Type, w);
    if (param_2 < 5 && (FIELD(uint8_t, base, off + 6) & 2) != 0) {
        int32_t local_c = 0;
        do {
            int32_t j = 0;
            int32_t ebp = 0;
            uint32_t p2 = (uint32_t)local_c & 1;
            uint8_t *esi = base + 4 + p2 * 0xd44;
            do {
                uint32_t d = FIELD(uint32_t, esi, -4);
                if ((d & 0xfff) != 0 &&
                    (uint16_t)CALL(Card_Kind, d & 0xfff) == 0x2fa &&
                    (FIELD(uint8_t, esi, 2) & 2) != 0) {
                    int32_t r = (int32_t)CALL(Place_FindMark, local_c, j, 0x2fa);
                    if (r >= 0 &&
                        (uint32_t)FIELD(uint8_t, (uint8_t *)Place_LinkValue, (ebp + (int32_t)p2 * 0x6a2 + r) * 2) == param_1) {
                        uint16_t v = FIELD(uint16_t, esi, 0);
                        if (v > (uint16_t)local_10 && (uint32_t)v != param_3) {
                            local_10 = v;
                            result = 0xa;
                        }
                    }
                }
                d = FIELD(uint32_t, esi, 0x2cc);
                if ((d & 0xfff) != 0 &&
                    (uint16_t)CALL(Card_Kind, d & 0xfff) == 0x479) {
                    uint32_t a = FIELD(uint16_t, esi, 0x2d2);
                    if (a & 2) {
                        uint32_t c = FIELD(uint32_t, esi, 0x358);
                        if (((a >> 1) & ~(c >> 5) & ~(c >> 1) & 1) != 0) {
                            uint16_t v = FIELD(uint16_t, esi, 0x2d0);
                            if (v > (uint16_t)local_10 && (uint32_t)v != param_3) {
                                uint16_t cx = FIELD(uint16_t, esi, 0x2d4);
                                if (cx != 0) {
                                    local_10 = v;
                                    result = cx;
                                }
                            }
                        }
                    }
                }
                ebp += 0x48;
                j++;
                esi += 0x90;
            } while (ebp < 0x168);
            local_c++;
        } while (local_c < 2);

        {
            uint32_t idx = 0;
            if (FIELD(uint16_t, (uint8_t *)Place_LinkCount, off) != 0) {
                uint8_t *edi = (uint8_t *)Place_LinkKind + off;
                do {
                    uint16_t cx = FIELD(uint16_t, edi, -0x40);
                    uint32_t u9 = cx & 0xff;
                    uint32_t u10 = (cx >> 8) & 0xff;
                    if ((FIELD(uint8_t, edi, 0) & 0xf) == 1) {
                        uint32_t s9 = u9 & 1;
                        uint8_t *slot = base + s9 * 0xd44 + u10 * 0x90;
                        if ((FIELD(uint32_t, slot, 0) & 0xfff) != 0 &&
                            (FIELD(uint8_t, slot, 0x8c) & 0x20) == 0) {
                            uint32_t g = GAME_VAR(uint32_t, Duel_Flags);
                            if ((g & 0x10000) == 0 && (g & 0x10) == 0) {
                                if (iVar7 == 0 ||
                                    (uint16_t)CALL(Card_Type, FIELD(uint16_t, slot, 0) & 0xfff) == 0x15) {
                                    if ((uint16_t)CALL(Card_Kind, FIELD(uint16_t, slot, 0) & 0xfff) == 0x60e) {
                                        uint16_t v = FIELD(uint16_t, slot, 4);
                                        if (v > (uint16_t)local_10 && (uint32_t)v != param_3) {
                                            result = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    idx++;
                    edi += 2;
                } while ((int32_t)idx < (int32_t)FIELD(uint16_t, (uint8_t *)Place_LinkCount, off));
            }
        }
        return result & 0xffff;
    }
    return result;
}
