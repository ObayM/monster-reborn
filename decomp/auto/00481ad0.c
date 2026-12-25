#include "../decomp.h"

/* Builds the entry at index idx: creates a new object, finds '?' in a string and patches it with a char, queries a virtual method with the string, then calls a virtual method on the entry's object */
GAME_FN(0x481ad0, THISCALL, uint32_t, Layout_LoadPicture, (uint8_t *self, int32_t idx)) {
    uint8_t *ent = FIELD(uint8_t *, self, 0x60) + idx * 8;
    uint32_t *local = (uint32_t *)(uintptr_t)&ORIG_STACK(uint32_t, 0x14);
    uint32_t t[4];
    uint32_t obj;
    uint32_t pos;
    uint32_t res;
    uint32_t o1, o2;
    uint8_t *p;
    uint32_t cp = (uint32_t)(uintptr_t)&ORIG_STACK(uint8_t, 0x34);

    CALL(AutoPtr_Reset, ent);
    obj = CALL(Mem_Alloc, 0x80);
    ORIG_STACK(uint32_t, 0x34) = obj;
    if (obj != 0) {
        obj = CALL(Surface_Construct, obj);
    }
    FIELD(uint32_t, ent, 4) = obj;
    FIELD(uint8_t, ent, 0) = 1;

    {
        uint32_t v = *(uint32_t *)(FIELD(uint8_t *, self, 8) + idx * 8);
        CALL(String_ConcatCStr, local, self + 0x7c, v);
    }

    ORIG_STACK(uint8_t, 0x34) = 0x3f;
    pos = CALL(String_Find, local, cp, 0, 1);
    if (pos != String_NoPosition) {
        if (local[2] < pos || local[1] == 0) {
            p = (uint8_t *)ADDR(String_Empty);
        } else {
            CALL(String_Freeze, local);
            p = (uint8_t *)local[1] + pos;
        }
        *p = Language_Letter;
    }

    ORIG_STACK(uint32_t, 0x34) = guest_frame() - 0x14;
    CALL(String_CopyConstruct, t, local);
    o1 = CALL(ImageList_GetSlot, self + 0x5c, idx);
    o2 = CALL(SharedRef_GetObject, o1);
    res = CALL_THIS(((uint32_t *)*(uint32_t *)o2)[0x54 / 4], o2, t[0], t[1], t[2], t[3], 1);

    if (pos != String_NoPosition) {
        if (res == 0) goto done;
        if (local[2] < pos || local[1] == 0) {
            p = (uint8_t *)ADDR(String_Empty);
        } else {
            CALL(String_Freeze, local);
            p = (uint8_t *)local[1] + pos;
        }
        *p = Language_FallbackLetter;
        CALL(String_CopyConstruct, t, local);
        o1 = CALL(ImageList_GetSlot, self + 0x5c, idx);
        o2 = CALL(SharedRef_GetObject, o1);
        res = CALL_THIS(((uint32_t *)*(uint32_t *)o2)[0x54 / 4], o2, t[0], t[1], t[2], t[3], 1);
    }
    if (res != 0) {
        uint32_t src = *(uint32_t *)(FIELD(uint8_t *, self, 8) + idx * 8);
        CALL(String_Construct, t, src, cp);
        o1 = CALL(ImageList_GetSlot, self + 0x5c, idx);
        o2 = CALL(SharedRef_GetObject, o1);
        res = CALL_THIS(((uint32_t *)*(uint32_t *)o2)[0x54 / 4], o2, t[0], t[1], t[2], t[3], 1);
    }

done:
    if (FIELD(uint8_t, self, 0x6c) != 0) {
        uint32_t e = *(uint32_t *)(FIELD(uint8_t *, self, 0x60) + idx * 8 + 4);
        uint32_t a = FIELD(uint32_t, self, 0x74);
        uint32_t b = FIELD(uint32_t, self, 0x70);
        uint32_t d = FIELD(uint32_t, self, 0x78);
        CALL_THIS(((uint32_t *)*(uint32_t *)e)[0x60 / 4], e, b, a, d);
    }

    if (local[1] != 0) {
        uint8_t *sp = (uint8_t *)local[1];
        uint8_t cv = sp[-1];
        if (cv == 0 || cv == 0xff) {
            CALL(Mem_Free, sp - 1);
        } else {
            sp[-1] = cv - 1;
        }
    }
    return res;
}
