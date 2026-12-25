#include "../decomp.h"

GAME_FN(0x591d10, CDECLCALL, uint32_t, Fusion_CanMake, (uint32_t side, uint32_t card, uint16_t *out))
{
    uint32_t id;
    uint16_t key;
    uint32_t idx;
    uint32_t p;
    int found;

    if ((uint16_t)CALL(Card_Type, card) >= 0x15u) return 0;
    if ((uint16_t)CALL(Card_Frame, card) != 2u) return 0;

    id = CALL(Card_Kind, card);
    if ((uint16_t)id >= 0x7d0u) id += 0xf830u;
    key = (uint16_t)id;

    if (CALL(Card_IsProhibited, card & 0xffffu, 0xffffffffu) != 0) return 0;

    found = 0;
    idx = 0;
    p = ADDR(Fusion_Pairs);
    for (;;) {
        if (*(const uint16_t *)p == key) { found = 1; break; }
        p += 6;
        idx++;
        if ((int32_t)p >= ADDR(Fusion_Triples)) break;
    }

    if (found) {
        uint32_t w2, w4, r1, r2, t;
        w2 = *(const uint16_t *)(0x5ecf12u + idx * 6u);
        w4 = *(const uint16_t *)(0x5ecf14u + idx * 6u);
        r1 = CALL(Fusion_FindMaterial, side, w2, 0xffffffffu, 0xffffffffu);
        out[1] = (uint16_t)r1;
        r2 = CALL(Fusion_FindMaterial, side, w4, r1, 0xffffffffu);
        out[0] = (uint16_t)r2;
        if ((uint16_t)r2 == 0xffffu) return 0;
        if (out[1] == 0xffffu) return 0;

        t = CALL(Fusion_MaterialId, side, r2);
        if (CALL(Card_IsFusionSubstitute, t & 0xffffu) != 0) {
            t = CALL(Fusion_MaterialId, side, (uint32_t)out[1]);
            if (CALL(Card_IsFusionSubstitute, t & 0xffffu) != 0) return 0;
        }
        if ((int32_t)CALL(Field_FindFreeZone, side) >= 0) return 1;
        if ((out[0] & 0x4000u) != 0) {
            if (CALL(Zone_IsUsable, side, (uint32_t)(out[0] & 0xfffu)) != 0) return 1;
        }
        if ((out[1] & 0x4000u) == 0) return 0;
        if (CALL(Zone_IsUsable, side, (uint32_t)(out[1] & 0xfffu)) == 0) return 0;
        return 1;
    } else {
        uint32_t idx2, p2, w2, w4, w6, r1, r2, r3, t;
        idx2 = 0;
        p2 = ADDR(Fusion_Triples);
        for (;;) {
            if (*(const uint16_t *)p2 == key) break;
            p2 += 8;
            idx2++;
            if ((int32_t)p2 >= ADDR(Ritual_List)) return 0;
        }
        w2 = *(const uint16_t *)(0x5ed04au + idx2 * 8u);
        w4 = *(const uint16_t *)(0x5ed04cu + idx2 * 8u);
        w6 = *(const uint16_t *)(0x5ed04eu + idx2 * 8u);
        r1 = CALL(Fusion_FindMaterial, side, w2, 0xffffffffu, 0xffffffffu);
        out[2] = (uint16_t)r1;
        r2 = CALL(Fusion_FindMaterial, side, w4, r1, 0xffffffffu);
        out[1] = (uint16_t)r2;
        r3 = CALL(Fusion_FindMaterial, side, w6, (uint32_t)out[2], r2);
        out[0] = (uint16_t)r3;

        if (out[0] == 0xffffu || out[1] == 0xffffu || out[2] == 0xffffu) return 0;

        t = CALL(Fusion_MaterialId, side, r3);
        if (CALL(Card_IsFusionSubstitute, t & 0xffffu) != 0) {
            t = CALL(Fusion_MaterialId, side, (uint32_t)out[1]);
            if (CALL(Card_IsFusionSubstitute, t & 0xffffu) != 0) return 0;
        }
        t = CALL(Fusion_MaterialId, side, (uint32_t)out[0]);
        if (CALL(Card_IsFusionSubstitute, t & 0xffffu) != 0) {
            t = CALL(Fusion_MaterialId, side, (uint32_t)out[2]);
            if (CALL(Card_IsFusionSubstitute, t & 0xffffu) != 0) return 0;
        }
        t = CALL(Fusion_MaterialId, side, (uint32_t)out[1]);
        if (CALL(Card_IsFusionSubstitute, t & 0xffffu) != 0) {
            t = CALL(Fusion_MaterialId, side, (uint32_t)out[2]);
            if (CALL(Card_IsFusionSubstitute, t & 0xffffu) != 0) return 0;
        }
        if ((int32_t)CALL(Field_FindFreeZone, side) >= 0) return 1;
        if ((out[0] & 0x4000u) != 0) {
            if (CALL(Zone_IsUsable, side, (uint32_t)(out[0] & 0xfffu)) != 0) return 1;
        }
        if ((out[1] & 0x4000u) != 0) {
            if (CALL(Zone_IsUsable, side, (uint32_t)(out[1] & 0xfffu)) != 0) return 1;
        }
        if ((out[2] & 0x4000u) == 0) return 0;
        if (CALL(Zone_IsUsable, side, (uint32_t)(out[2] & 0xfffu)) == 0) return 0;
        return 1;
    }
}
