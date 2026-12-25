#include "../decomp.h"

/* installs a freshly built object into a ref slot: release the old one via vtable, then link the new one */
static void Slot_Replace_4717f0(uint8_t *slot, uint32_t obj) {
    CALL_THIS(FIELD(uint32_t *, slot, 0)[1], slot);
    if (obj) {
        FIELD(uint32_t, slot, 4) = obj;
        FIELD(uint32_t, slot, 0xc) = (uint32_t)slot;
        FIELD(uint32_t, slot, 8) = (uint32_t)slot;
    }
}

static void Slot_Release_4717f0(uint8_t *slot) {
    CALL_THIS(FIELD(uint32_t *, slot, 0)[1], slot);
}

/* builds "<name><str><ext>.ydc" style path and loads it; returns the loader's result */
static uint32_t Ydc_Load_4717f0(uint8_t *self, int withFlag) {
    uint32_t t1[4] = {0, 0, 0, 0};
    uint32_t t2[4] = {0, 0, 0, 0};
    uint32_t tmp[4] = {0, 0, 0, 0};
    uint32_t r1, r2, r3, ctx, res;

    r1 = CALL(String_ConcatCStr, (uint32_t)t1, (uint32_t)(self + 0x288), 0x5ec648);
    r2 = CALL(TextInput_GetText, self + 0x2a8);
    r3 = CALL(String_ConcatCStr, (uint32_t)t2, r1, r2);
    CALL(String_ConcatCStr, (uint32_t)tmp, r3, STR(0x5ebc84, ".ydc"));

    ctx = CALL(DeckFile_GetCurrent);
    if (withFlag) {
        res = CALL(DeckStore_LoadDeck, ctx, 0, tmp[0], tmp[1], tmp[2], tmp[3], 1);
    } else {
        res = CALL(DeckStore_SaveDeck, ctx, 0, tmp[0], tmp[1], tmp[2], tmp[3]);
    }

    CALL(String_Tidy, (uint32_t)t2, 1);
    CALL(String_Tidy, (uint32_t)t1, 1);
    return res;
}

/* creates a 0x348 dialog object with string id and installs it in the slot at 0xfd4 */
static void Dlg348_Make_4717f0(uint8_t *self, uint32_t id) {
    uint32_t obj = CALL(Mem_Alloc, 0x348);
    uint32_t res = 0;
    if (obj) {
        uint32_t o16[4] = {0, 0, 0, 0};
        uint8_t dummy = 0;
        uint32_t s, t;
        s = CALL(Dialog_Text, id);
        CALL(String_Construct, (uint32_t)o16, s, (uint32_t)&dummy);
        t = CALL(Panel_GetMouse, self);
        res = CALL(WarningWindow_Construct, obj, t, o16[0], o16[1], o16[2], o16[3], 0x190, 0x12c);
    }
    Slot_Replace_4717f0(self + 0xfd4, res);
}

/* creates a 0x1c0 object and installs it in the slot at off */
static void Obj1c0_Make_4717f0(uint8_t *self, uint32_t off) {
    uint32_t obj = CALL(Mem_Alloc, 0x1c0);
    uint32_t res = 0;
    if (obj) {
        res = CALL(NoticeWindow_Construct, obj, FIELD(uint32_t, self, 0x9c), 0, 0x190, 0x12c);
    }
    Slot_Replace_4717f0(self + off, res);
}

/* creates a 0x288 object and installs it in the slot at 0xfb4 */
static void Obj288_Make_4717f0(uint8_t *self, uint32_t vx, uint32_t vy) {
    uint32_t obj = CALL(Mem_Alloc, 0x288);
    uint32_t res = 0;
    if (obj) {
        res = CALL(QuestionWindow_Construct, obj, 0, FIELD(uint32_t, self, 0x9c), vx, vy);
    }
    Slot_Replace_4717f0(self + 0xfb4, res);
}

/* Loads or saves once confirmed, asking first where needed. */
GAME_FN(0x4717f0, THISCALL, void, ListScreen_UpdateAnswer, (uint8_t *self)) {
    uint32_t state = FIELD(uint32_t, self, 0x264);
    uint32_t sub, r, res, obj, vx, vy;

    if (state - 1 > 3) return;

    switch (state) {
    case 1:
        sub = FIELD(uint32_t, self, 0x260);
        switch (sub) {
        case 0:
            r = CALL(ListScreen_FindName, self);
            if (r == 0) goto set0;
            res = Ydc_Load_4717f0(self, 1);
            FIELD(uint32_t, GAME_VAR(uint8_t *, ADDR(DeckTable_Current)), 0xa40) = 0;
            FIELD(uint32_t, GAME_VAR(uint8_t *, ADDR(DeckTable_Current)), 0xa44) = 0;
            FIELD(uint32_t, GAME_VAR(uint8_t *, ADDR(DeckTable_Current)), 0xa3c) = 0;
            FIELD(uint32_t, GAME_VAR(uint8_t *, ADDR(DeckTable_Current)), 0xc) = 0;
            FIELD(uint32_t, GAME_VAR(uint8_t *, ADDR(DeckTable_Current)), 0x1c) = 0;
            if (res == 0) {
                FIELD(uint32_t, self, 0xc0) = 0;
                FIELD(uint32_t, self, 0xc4) = 3;
                CALL(PointerGlide_Start, Pointer_Object, FIELD(uint32_t, self, 0xb0), FIELD(uint32_t, self, 0xb4));
                FIELD(uint32_t, GAME_VAR(uint8_t *, ADDR(DeckTable_Current)), 0x1ac) = 10;
                goto set0;
            }
            if (res == 10) {
                Dlg348_Make_4717f0(self, 0x102b);
                FIELD(uint32_t, self, 0x264) = 3;
            } else if (res == 11) {
                Dlg348_Make_4717f0(self, 0x102a);
                FIELD(uint32_t, self, 0x264) = 4;
            } else {
                Dlg348_Make_4717f0(self, 0x1029);
                FIELD(uint32_t, self, 0x264) = 3;
            }
            return;
        case 1:
            r = CALL(ListScreen_FindName, self);
            if (r == 0) {
                CALL(DeckTable_StoreDeck, (uint32_t)DeckTable_Current);
                Ydc_Load_4717f0(self, 0);
                Obj1c0_Make_4717f0(self, 0xfc4);
                FIELD(uint32_t, self, 0x264) = FIELD(uint32_t, self, 0x264) + 2;
                return;
            }
            vx = 0; vy = 0;
            CALL(Panel_GetCenter, self, (uint32_t)&vx, (uint32_t)&vy);
            Obj288_Make_4717f0(self, vx, vy);
            FIELD(uint32_t, self, 0x264) = FIELD(uint32_t, self, 0x264) + 1;
            return;
        case 3:
        case 5:
            r = CALL(ListScreen_FindName, self);
            if (r == 0) goto set0;
            FIELD(uint32_t, self, 0xfe4) = 0;
            goto fe3;
        case 4:
            r = CALL(ListScreen_FindName, self);
            if (r == 0) {
                FIELD(uint32_t, self, 0x264) = FIELD(uint32_t, self, 0x264) + 2;
                return;
            }
            vx = 0; vy = 0;
            CALL(Panel_GetCenter, self, (uint32_t)&vx, (uint32_t)&vy);
            Obj288_Make_4717f0(self, vx, vy);
            FIELD(uint32_t, self, 0x264) = FIELD(uint32_t, self, 0x264) + 1;
            return;
        default:
            return;
        }
    case 2:
        sub = FIELD(uint32_t, self, 0x260);
        if (sub == 1) {
            obj = FIELD(uint32_t, self, 0xfb8);
            if (obj == 0) return;
            if (FIELD(uint32_t, obj, 0xc4) != 4) return;
            if (FIELD(uint32_t, obj, 0x280) == 0) {
                CALL(DeckTable_StoreDeck, (uint32_t)DeckTable_Current);
                res = Ydc_Load_4717f0(self, 0);
                if (res == 0) {
                    Obj1c0_Make_4717f0(self, 0xfc4);
                    FIELD(uint32_t, self, 0x264) = FIELD(uint32_t, self, 0x264) + 1;
                    Slot_Release_4717f0(self + 0xfb4);
                    return;
                }
            } else {
                FIELD(uint32_t, self, 0x264) = 0;
            }
            Slot_Release_4717f0(self + 0xfb4);
            return;
        }
        if (sub != 4) return;
        obj = FIELD(uint32_t, self, 0xfb8);
        if (obj == 0) return;
        if (FIELD(uint32_t, obj, 0xc4) != 4) return;
        if (FIELD(uint32_t, obj, 0x280) == 0) {
            FIELD(uint32_t, self, 0x264) = state + 1;
        } else {
            FIELD(uint32_t, self, 0x264) = 0;
        }
        Slot_Release_4717f0(self + 0xfb4);
        return;
    case 3:
        sub = FIELD(uint32_t, self, 0x260);
        if (sub == 0) {
            obj = FIELD(uint32_t, self, 0xfd8);
            if (obj == 0) return;
            if (FIELD(uint32_t, obj, 0xc4) != 4) return;
            Slot_Release_4717f0(self + 0xfd4);
            goto set0;
        }
        if (sub == 1) {
            obj = FIELD(uint32_t, self, 0xfc8);
            if (obj == 0) return;
            if (FIELD(uint32_t, obj, 0xc4) != 4) return;
            FIELD(uint32_t, self, 0xc0) = 0;
            FIELD(uint32_t, self, 0xc4) = 3;
            CALL(PointerGlide_Start, Pointer_Object, FIELD(uint32_t, self, 0xb0), FIELD(uint32_t, self, 0xb4));
            Slot_Release_4717f0(self + 0xfc4);
            goto set0;
        }
        if (sub != 4) return;
        FIELD(uint32_t, self, 0xfe4) = 0;
        goto fe3;
    default: /* 4 */
        if (FIELD(uint32_t, self, 0x260) != 0) return;
        obj = FIELD(uint32_t, self, 0xfd8);
        if (obj == 0) return;
        if (FIELD(uint32_t, obj, 0xc4) != 4) return;
        Slot_Release_4717f0(self + 0xfd4);
        FIELD(uint32_t, GAME_VAR(uint8_t *, ADDR(DeckTable_Current)), 0x1ac) = 1;
        goto fe3;
    }

fe3:
    FIELD(uint32_t, self, 0xc0) = 0;
    FIELD(uint32_t, self, 0xc4) = 3;
    CALL(PointerGlide_Start, Pointer_Object, FIELD(uint32_t, self, 0xb0), FIELD(uint32_t, self, 0xb4));
set0:
    FIELD(uint32_t, self, 0x264) = 0;
}
