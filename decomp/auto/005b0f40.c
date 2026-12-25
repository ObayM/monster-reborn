#include "../decomp.h"

typedef struct SlotInfo {
    uint32_t id;   /* 0x00 */
    int32_t v1;    /* 0x04 */
    int32_t v2;    /* 0x08 */
} SlotInfo;
_Static_assert(offsetof(SlotInfo, id) == 0 && offsetof(SlotInfo, v1) == 4 && offsetof(SlotInfo, v2) == 8, "SlotInfo");

/* updates a packed card/battle word and stat differences */
GAME_FN(0x5b0f40, CDECLCALL, void, sub_5b0f40, (uint32_t side, uint32_t slot, uint32_t field, uint16_t *out))
{
    SlotInfo infoA;
    SlotInfo infoB;
    int32_t p1 = 0;
    int32_t p3 = 0;
    uint32_t other = 1u - side;
    uint32_t sideOppOff = ((1u - side) & 1u) * 0xd44u;

    uint8_t bVar1 = *((uint8_t *)&GAME_VAR(uint8_t, Place_Flags) + (field * 0x90u + sideOppOff));
    uint32_t flag = bVar1 & 1u;

    CALL(Slot_CallGuarded, side, slot, (uint32_t)&infoA);
    CALL(sub_5addc0, other, field, (uint32_t)&infoB);

    uint32_t idA = CALL(Card_Kind, infoA.id) & 0xffffu;
    if (idA == 0x1ddu) {
        if ((uint8_t)(infoB.id >> 16) == 0x06u) {
            infoA.v1 = (int32_t)((uint32_t)infoA.v1 + 1000u);
        }
    } else if (idA == 0x4e5u) {
        if ((uint8_t)(infoB.id >> 16) == 0x0fu) {
            infoA.v1 = (int32_t)((uint32_t)infoA.v1 + 2000u);
            infoA.v2 = (int32_t)((uint32_t)infoA.v2 + 2000u);
        }
    }

    uint32_t idB = CALL(Card_Kind, infoB.id) & 0xffffu;
    if (idB == 0x11fu) {
        if ((uint8_t)(infoA.id >> 16) == 0x01u) {
            infoB.v2 = (int32_t)CALL(sub_5be050, (uint32_t)infoB.v2);
        }
    } else if (idB == 0x4e5u) {
        if ((uint8_t)(infoA.id >> 16) == 0x0fu) {
            infoB.v1 = (int32_t)((uint32_t)infoB.v1 + 2000u);
            infoB.v2 = (int32_t)((uint32_t)infoB.v2 + 2000u);
        }
    }

    int32_t m = (int32_t)CALL(Place_CountAttached, side, slot, 0x291u);
    int32_t k = (int32_t)CALL(sub_5be050, (uint32_t)infoB.v1);
    int32_t newV1 = (int32_t)((uint32_t)infoA.v1 + (uint32_t)m * (uint32_t)k);

    uint32_t base = ((((field & 7u) << 3) | (slot & 7u)) << 4);
    uint16_t w = (uint16_t)(((uint32_t)out[0] & 0xf005u) | base);

    infoA.v1 = newV1;
    out[0] = w;
    out[1] = 0;

    int32_t cmpStat = flag ? infoB.v2 : infoB.v1;
    int32_t aStat = newV1;

    if (aStat == cmpStat) {
        if (flag == 0 && aStat > 0) {
            out[0] = (uint16_t)(out[0] | 0x0c00u);
        }
    } else if (aStat > cmpStat) {
        int32_t diff = (int32_t)((uint32_t)aStat - (uint32_t)cmpStat);

        if (flag == 0) {
            out[0] = (uint16_t)(out[0] | 0x0800u);
            p1 = diff;
        } else {
            uint16_t cid = (uint16_t)CALL(Card_Kind, infoA.id);
            if (cid == 0x53du) {
                p1 = diff;
            } else {
                if (CALL(Place_CountAttachedBy, side, slot, 0x521u, side) != 0) {
                    p1 = diff;
                } else if (CALL(Place_CountAttachedBy, side, slot, 0x604u, side) != 0) {
                    p1 = diff;
                }
            }

            if (CALL(Place_CountAttachedBy, side, slot, 0x521u, other) != 0) {
                p3 = diff;
            } else if (CALL(Place_CountAttachedBy, side, slot, 0x604u, other) != 0) {
                p3 = diff;
            }

            out[0] = (uint16_t)(out[0] | 0x0800u);
        }
    } else {
        int32_t diff = (int32_t)((uint32_t)cmpStat - (uint32_t)aStat);
        p3 = diff;
        if (flag == 0) {
            out[0] = (uint16_t)(out[0] | 0x0400u);
        }
    }

    if ((*(uint32_t *)((uint8_t *)&GAME_VAR(uint32_t, Player_State) + sideOppOff) & 0x400000u) != 0) {
        out[0] = (uint16_t)(out[0] & 0xf7ffu);
        p1 = 0;
    }

    uint32_t sideOff = (side & 1u) * 0xd44u;
    if ((*(uint32_t *)((uint8_t *)&GAME_VAR(uint32_t, Player_State) + sideOff) & 0x400000u) != 0) {
        out[0] = (uint16_t)(out[0] & 0xfbffu);
        p3 = 0;
    }

    if (p1 > 0) {
        if ((int32_t)CALL(Field_CountActive, other, 0x58fu) > 0) {
            if (CALL(Terrain_Is, 0x14du) != 0) {
                p1 = 0;
            }
        }
    }

    if (p3 > 0) {
        if ((int32_t)CALL(Field_CountActive, side, 0x58fu) > 0) {
            if (CALL(Terrain_Is, 0x14du) != 0) {
                p3 = 0;
            }
        }
    }

    uint32_t idFinal = CALL(Card_Kind, infoA.id) & 0xffffu;
    if (idFinal == 0x199u) {
        if ((uint8_t)(infoB.id >> 24) == 0x02u) {
            out[0] = (uint16_t)(out[0] | 0x0800u);
        }
    } else if (idFinal == 0x4cfu) {
        out[0] = (uint16_t)(out[0] & 0xfbffu);
        p3 = 0;
        p1 = (flag != 0) ? 0 : 500;
    } else if (idFinal == 0x4e3u) {
        if (infoB.v1 >= 0x76c) {
            out[0] = (uint16_t)(out[0] & 0xfbffu);
        }
    }

    uint16_t diffw = (uint16_t)((uint32_t)p1 - (uint32_t)p3);
    out[1] = diffw;

    int32_t cond;
    if ((int16_t)diffw > 0) {
        cond = 1;
    } else {
        uint16_t cur = out[0];
        uint32_t eax = (uint32_t)cur & 0x400u;
        uint32_t edx = ((uint32_t)cur >> 1) & 0x400u;
        cond = (edx > eax) ? 1 : 0;
    }

    out[0] = (uint16_t)((out[0] & 0xfff7u) | ((uint32_t)(cond & 1) << 3));
}
