#include "../decomp.h"

/* checks selection/mask state against game tables selected by a byte at Ask_RunStep */
typedef struct Obj590ba0 Obj590ba0;
struct Obj590ba0 {
    uint8_t  pad00[4]; /* 0x00 */
    uint8_t  flags04;  /* 0x04 */
    uint8_t  pad05;    /* 0x05 */
    uint16_t w06;      /* 0x06 */
    uint16_t mask[2];  /* 0x08 */
};
_Static_assert(offsetof(Obj590ba0, flags04) == 4, "Obj590ba0.flags04");
_Static_assert(offsetof(Obj590ba0, w06) == 6, "Obj590ba0.w06");
_Static_assert(offsetof(Obj590ba0, mask) == 8, "Obj590ba0.mask");

typedef struct Ctx590ba0 Ctx590ba0;
struct Ctx590ba0 {
    uint8_t  pad00[2]; /* 0x00 */
    uint16_t w02;      /* 0x02 */
    uint8_t  pad04[2]; /* 0x04 */
    uint16_t w06;      /* 0x06 */
};
_Static_assert(offsetof(Ctx590ba0, w02) == 2, "Ctx590ba0.w02");
_Static_assert(offsetof(Ctx590ba0, w06) == 6, "Ctx590ba0.w06");

GAME_FN(0x590ba0, CDECLCALL, uint16_t, Run_CollectedPower, (Obj590ba0 *obj, Ctx590ba0 *ctx)) {
    uint32_t uVar4;
    uint32_t b1;
    uint8_t selector;
    uint32_t outer;
    uint32_t j;

    if ((obj->flags04 & 4) != 0) return 0;
    if (CALL(Effect_TargetIsThere, obj, 0, 0) == 0) return 0;

    uVar4 = CALL(Effect_GetTarget, obj, 0);
    b1 = (uVar4 >> 8) & 0xff;
    selector = GAME_VAR(uint8_t, Ask_RunStep);

    if (selector == 0x7e) {
        uint32_t combined = ((uint32_t)obj->mask[1] << 16) | (uint32_t)obj->mask[0];
        CALL(Field_DestroyBy, obj, combined);
        CALL(Trigger_Release);
        return 0;
    }
    if (selector == 0x7f) {
        for (outer = 0; outer < 2; outer++) {
            uint32_t uVar6 = ((uint32_t)GAME_VAR(uint8_t, Duel_Phase) & 1u) ^ outer;
            uint8_t *rec = (uint8_t *)SpellPlace_Card + uVar6 * 0xd44u;
            for (j = 5; j < 10; j++, rec += 0x90) {
                uint32_t v = (uint32_t)(*(uint16_t *)(void *)rec) & 0xfffu;
                if (v == 0) continue;
                if (CALL(Card_IsLasting, uVar6, j, v) == 0) continue;
                if ((int32_t)CALL(Place_FindLink, uVar4 & 0xff, b1, uVar6, j) >= 0) continue;
                if (CALL(Place_EquipFits, uVar6, j, uVar4 & 0xff, b1) == 0) {
                    obj->mask[uVar6] = (uint16_t)(obj->mask[uVar6] | (uint16_t)(1u << (j & 31)));
                } else if ((rec[0x8c] & 2) == 0) {
                    CALL(Place_MoveLinkTo, (j << 8) | uVar6, uVar4);
                    return 0x7f;
                } else if (uVar6 == (uint32_t)(ctx->w02 & 1) &&
                           j == (uint32_t)((ctx->w02 >> 1) & 0x1f)) {
                    ctx->w06 = obj->w06;
                }
            }
        }
        return 0x7e;
    }
    if (selector == 0x80) {
        obj->mask[0] = 0;
        obj->mask[1] = 0;
        CALL(Trigger_Hold);
        return 0x7f;
    }
    return 0;
}
