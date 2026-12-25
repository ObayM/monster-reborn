#include "../decomp.h"

/* picks the cheapest eligible candidate index using three successively looser scans of two card arrays */
GAME_FN(0x5aef60, CDECLCALL, uint32_t, sub_5aef60, (uint32_t param_1, uint32_t param_2))
{
    uint32_t sel = param_2 & 1u;
    uint32_t esi = sel * 0xd44u;
    uint32_t best = 0xffffffffu;
    uint32_t bestCost = 9999u;
    uint32_t i;

    /* pass 1: global array at Player_Hand + esi, strictest filter */
    if (GAME_VAR(uint8_t, Player_HandCount + esi) != 0) {
        i = 0;
        do {
            uint32_t id = (uint32_t)GAME_VAR(uint16_t, Player_Hand + esi + i * 4u) & 0xfffu;
            if (id != 0) {
                uint16_t t1 = (uint16_t)CALL(Card_Type, id);
                if (t1 < 0x15) {
                    uint16_t t2 = (uint16_t)CALL(Card_Frame, id);
                    if (t2 == 0) {
                        uint32_t cid = CALL(Card_Kind, id);
                        uint32_t r = CALL(sub_5ae3e0, param_2, 1, cid, id);
                        if (r == 0) {
                            uint32_t v1 = (uint32_t)(uint16_t)CALL(Card_Defense, id);
                            uint32_t v2 = CALL(Card_Attack, id) & 0xffffu;
                            uint32_t cost = v1 + v2;
                            if ((int32_t)cost < (int32_t)bestCost) {
                                bestCost = cost;
                                best = i;
                            }
                        }
                    }
                }
            }
            i++;
        } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, Player_HandCount + esi));
        if ((int32_t)best > -1)
            return best;
    }

    /* pass 2: param_1 array at +0x6d0, drops the Card_Frame check */
    bestCost = 9999u;
    if (GAME_VAR(uint8_t, Player_HandCount + esi) != 0) {
        i = 0;
        do {
            uint32_t id = (uint32_t)GAME_VAR(uint16_t, param_1 + esi + 0x6d0u + i * 4u) & 0xfffu;
            if (id != 0) {
                uint16_t t1 = (uint16_t)CALL(Card_Type, id);
                if (t1 < 0x15) {
                    uint32_t cid = CALL(Card_Kind, id);
                    uint32_t r = CALL(sub_5ae3e0, param_2, 1, cid, id);
                    if (r == 0) {
                        uint32_t v1 = (uint32_t)(uint16_t)CALL(Card_Defense, id);
                        uint32_t v2 = CALL(Card_Attack, id) & 0xffffu;
                        uint32_t cost = v1 + v2;
                        if ((int32_t)cost < (int32_t)bestCost) {
                            bestCost = cost;
                            best = i;
                        }
                    }
                }
            }
            i++;
        } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, Player_HandCount + esi));
    }
    if ((int32_t)best > -1)
        return best;

    /* pass 3: param_1 array at +0x6d0, no id/filter checks at all */
    bestCost = 9999u;
    if (GAME_VAR(uint8_t, Player_HandCount + esi) != 0) {
        i = 0;
        do {
            uint32_t id = (uint32_t)GAME_VAR(uint16_t, param_1 + esi + 0x6d0u + i * 4u) & 0xfffu;
            uint32_t cid = CALL(Card_Kind, id);
            uint32_t r = CALL(sub_5ae3e0, param_2, 1, cid, id);
            if (r == 0) {
                uint32_t v1 = (uint32_t)(uint16_t)CALL(Card_Defense, id);
                uint32_t v2 = CALL(Card_Attack, id) & 0xffffu;
                uint32_t cost = v1 + v2;
                if ((int32_t)cost < (int32_t)bestCost) {
                    bestCost = cost;
                    best = i;
                }
            }
            i++;
        } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, Player_HandCount + esi));
    }
    return best;
}
