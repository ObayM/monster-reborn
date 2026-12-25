#include "../decomp.h"

typedef struct SRef_405cb0 SRef_405cb0;
struct SRef_405cb0 {
    uint32_t vtbl;      /* 0x00 */
    uint32_t obj;       /* 0x04 */
    SRef_405cb0 *next;  /* 0x08 */
    SRef_405cb0 *prev;  /* 0x0c */
};

static void Advance_405cb0(void) {
    uint32_t v = GAME_VAR(uint32_t, Command_State);
    GAME_VAR(uint32_t, Command_State) = v ^ (((v + 1) ^ v) & 0x7f);
}

static int RunObjs_405cb0(void) {
    uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
    uint32_t p = FIELD(uint32_t, base, 0x132c);
    uint32_t end = base + 0x1330;
    if (p != FIELD(uint32_t, base, 0x1330)) {
        do {
            uint32_t obj = FIELD(uint32_t, p, 4);
            uint32_t vt = FIELD(uint32_t, obj, 0);
            uint32_t r = CALL_THIS(FIELD(uint32_t, vt, 4), obj);
            if ((r & 0xff) != 0) return 1;
            p += 0x10;
        } while (p != FIELD(uint32_t, end, 0));
    }
    return 0;
}

/* state machine step for a pending card/summon action driven by globals Event_Current/Event_Arg2 and Command_State */
GAME_FN(0x405cb0, CDECLCALL, void, sub_405cb0, (void)) {
    uint32_t l28 = (GAME_VAR(uint32_t, Event_Current) & 0xffff) >> 15;
    uint32_t pa = CALL(Card_FromKind, (uint32_t)(uint16_t)(GAME_VAR(uint32_t, Event_Current) >> 16));
    uint32_t d4 = GAME_VAR(uint32_t, Event_Arg2);
    uint32_t uVar12 = d4 & 0xff;
    uint32_t l24 = (d4 >> 8) & 0xff;
    uint32_t uVar11 = (d4 >> 16) & 0xff;
    uint32_t l14 = d4 >> 24;
    uint32_t l20 = 5;
    if ((int32_t)l24 >= 5) l24 -= 5;
    if ((uint16_t)CALL(Card_Type, pa) == 0x16 &&
        (uint16_t)CALL(Card_SpellIcon, pa) == 2) {
        l20 = 10;
        l24 = 0;
    }
    uint32_t st = GAME_VAR(uint32_t, Command_State) & 0x7f;
    if (st > 3) return;
    if (st == 0) {
        if (l14 == 0) {
            if (uVar11 == 0) {
                uint32_t r = CALL(Card_Kind, pa);
                CALL(sub_403c50, l28, r & 0xffff);
            } else {
                uint32_t r = CALL(Card_Kind, pa);
                CALL(sub_403bc0, l28, r & 0xffff);
            }
        }
        Advance_405cb0();
        return;
    }
    if (st == 3) {
        if (RunObjs_405cb0()) return;
        GAME_VAR(uint32_t, Command_State) &= 0xffffbfff;
        return;
    }
    if (st == 2) {
        if (uVar11 == 0) {
            uint32_t w = (((l24 & 0xff) << 5 | (l20 & 0x1f)) << 1) | (l28 & 1);
            uint32_t obj, base;
            SRef_405cb0 s;
            l14 = (l14 & 0xffff0000u) | (w & 0xffff);
            obj = CALL(new_54a1d0, 0x144);
            if (obj != 0) {
                obj = CALL(DuelEffect_Ctor, obj, pa & 0xffff, (uint32_t)&l14);
            }
            base = GAME_VAR(uint32_t, 0x5f3280);
            s.obj = 0;
            s.vtbl = 0x5da438;
            s.prev = 0;
            s.next = 0;
            CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (uint32_t)&s);
            if (obj != 0) {
                s.obj = obj;
                s.prev = &s;
                s.next = &s;
            }
            CALL(Vector_InsertN_40c570, base + 0x1328, FIELD(uint32_t, base + 0x1328, 8), 1, (uint32_t)&s);
            s.vtbl = 0x5da438;
            CALL(SharedRef_Release, (uint32_t)&s);
            Advance_405cb0();
            return;
        }
        if (l14 == 0) {
            uint32_t r = CALL(Card_Kind, pa);
            CALL(sub_403bf0, l28, r & 0xffff);
        }
        Advance_405cb0();
        return;
    }
    /* state 1 */
    {
        uint32_t w1, w2, sum;
        uint32_t uStack1c = 0;
        uint16_t uStack2a;
        if (RunObjs_405cb0()) return;
        CALL(Card_Copy, 0xa558b0, Player_Hand + 4 * (uVar12 + (l28 & 1) * 0x351));
        w1 = (((uVar12 | (uVar11 << 9)) << 6) | (l28 & 1) | 0x16) & 0xffff;
        w2 = (((((l24 & 0xff) | (uVar11 << 9)) << 5) | (l20 & 0x1f)) << 1 | (l28 & 1)) & 0xffff;
        uStack1c = w1;
        uStack2a = (uint16_t)w2;
        CALL(Card_TakeAway, w1 & 1, (w1 >> 1) & 0x1f, (w1 >> 6) & 0xff);
        sum = l20 + l24;
        CALL(Place_PutSpell, l28, sum, 0xa558b0, uVar11);
        CALL(Command_ShowCardMove, pa, (uint32_t)&uStack1c, (uint32_t)&uStack2a);
        if (l14 == 0 && uVar11 != 0) {
            CALL(Place_SetFlag, l28, sum, 1, 1);
        }
        Advance_405cb0();
    }
}
