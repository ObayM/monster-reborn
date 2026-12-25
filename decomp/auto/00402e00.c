#include "../decomp.h"

/* Plays a voice line, with its bust-up animation if it has one. */
GAME_FN(0x402e00, CDECLCALL, void, BustUp_Play, (int32_t param_1, int32_t param_2)) {
    uint32_t strs[12];   /* three string objects, the callees fill them */
    uint32_t *obj = strs, *tmp20 = strs + 4, *tmp10 = strs + 8;
    uint32_t len, i, r1, r2, mem, res, p, s;
    const char *src;
    char *dst;
    uint8_t c;

    if (param_2 == 0) {
        return;
    }

    if (param_1 == 0) {
        mem = CALL(Mem_Alloc, 0x18);
        if (mem != 0) {
            CALL(ScreenObject_Construct, mem, 1);
            FIELD(uint32_t, mem, 0x10) = (uint32_t)param_2;
            FIELD(uint32_t, mem, 0x14) = 0;
            FIELD(uint32_t, mem, 0) = ADDR(SoundCue_Vtable);
            CALL(Sound_Play, (uint32_t)param_2, 0);
            CALL(DuelField_AddOverlay, mem);
            return;
        }
        CALL(DuelField_AddOverlay, 0);
        return;
    }

    *(uint8_t *)&obj[0] = (uint8_t)param_2;
    CALL(String_Tidy, (uint32_t)obj, 0);

    src = (const char *)STR(0x5eb564, "bust_up/reaction");
    len = 0;
    while (src[len] != '\0') {
        len++;
    }

    if ((uint8_t)CALL(String_Reserve, (uint32_t)obj, len, 1) != 0) {
        dst = (char *)obj[1];
        for (i = 0; i < len; i++) {
            dst[i] = src[i];
        }
        CALL(String_SetLength, (uint32_t)obj, len);
    }

    r1 = CALL(String_FromInt64, (uint32_t)tmp10, (uint32_t)param_1, (uint32_t)(param_1 >> 31), 2);
    r2 = CALL(String_ConcatCStr, (uint32_t)tmp20, r1, ADDR(Text_TxtSuffix));
    CALL(String_AppendSub, (uint32_t)obj, r2, 0, String_NoPosition);
    CALL(String_Tidy, (uint32_t)tmp20, 1);

    p = tmp10[1];
    if (p != 0) {
        c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }

    mem = CALL(Mem_Alloc, 0xbc);
    if (mem != 0) {
        s = obj[1];
        if (s == 0) {
            s = ADDR(String_Empty);
        }
        res = CALL(BustUpReaction_Construct, mem, s, (uint32_t)param_2, 1);
    } else {
        res = 0;
    }
    CALL(DuelField_AddOverlay, res);

    p = obj[1];
    if (p != 0) {
        c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
}
