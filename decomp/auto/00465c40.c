#include "../decomp.h"

typedef struct SmartObj {
    uint32_t tag;    /* 0x00 */
    uint32_t ptr;    /* 0x04 */
    uint8_t owned;   /* 0x08 */
    uint8_t pad[3];  /* 0x09 */
} SmartObj;
_Static_assert(offsetof(SmartObj, ptr) == 4 && offsetof(SmartObj, owned) == 8 && sizeof(SmartObj) == 12, "SmartObj");

static uint32_t ExtractAt(uint32_t sel, uint32_t addr) {
    switch (sel) {
    case 0: return CALL(Card_SortRank, *(volatile uint32_t *)addr) & 0xffffu;
    case 1: return CALL(Card_Attack, *(volatile uint32_t *)addr) & 0xffffu;
    case 2: return CALL(Card_Defense, *(volatile uint32_t *)addr) & 0xffffu;
    case 3: return CALL(Card_Type, *(volatile uint32_t *)addr) & 0xffffu;
    case 4: return CALL(Card_Attribute, *(volatile uint32_t *)addr) & 0xffffu;
    case 5: return CALL(Card_Level, *(volatile uint32_t *)addr) & 0xffffu;
    case 6: return CALL(Card_Frame, *(volatile uint32_t *)addr) & 0xffffu;
    case 7: return CALL(Card_SpellIcon, *(volatile uint32_t *)addr) & 0xffffu;
    default: return 0;
    }
}

/* finds the index of a list entry whose extracted field matches, scanning with a comparator over a temp copy */
GAME_FN(0x465c40, THISCALL, int32_t, DeckTable_FindEntry,
        (uint32_t self, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5))
{
    SmartObj A, B;
    uint32_t vec;
    uint8_t *vecp;
    int32_t count;
    uint32_t alloc, tmp, sel, val;
    int32_t idx, pos;

    A.tag = ADDR(AutoArray_Vtable);
    A.ptr = 0;
    A.owned = 0;

    vec = param_2;
    if (param_5 == 0) {
        vec = self + (param_2 + 0xb) * 0x10;
    } else if (param_5 == 1) {
        vec = self + (param_2 + 7) * 0x10;
    }
    vecp = (uint8_t *)vec;

    {
        uint32_t beg = *(uint32_t *)(vecp + 4);
        if (beg == 0) count = 0;
        else count = (int32_t)(*(uint32_t *)(vecp + 8) - beg) >> 4;
    }

    alloc = (uint32_t)CALL(Mem_Alloc, (uint32_t)count * 12u);
    if (alloc == 0) {
        tmp = 0;
    } else {
        int32_t last = (int32_t)((uint32_t)count - 1u);
        if (last >= 0) {
            uint32_t n = (uint32_t)last + 1u;
            uint32_t p = alloc;
            do {
                CALL(CardEntry_Construct, (void *)p);
                p += 0xc;
            } while (--n != 0);
        }
        tmp = alloc;
    }

    tmp = (uint32_t)CALL(AutoArray_Construct, (void *)&B, tmp);
    CALL(OwnedArray_MoveFrom, (void *)&A, tmp);

    B.tag = ADDR(AutoArray_Vtable);
    CALL(AutoArray_Free, (void *)&B);

    {
        int32_t i = 0;
        uint32_t srcOff = 0;
        uint32_t dstOff = 0;
        for (;;) {
            uint32_t beg = *(uint32_t *)(vecp + 4);
            if (beg == 0) count = 0;
            else count = (int32_t)(*(uint32_t *)(vecp + 8) - beg) >> 4;
            if (i >= count) break;
            uint32_t src = *(uint32_t *)((uint8_t *)beg + srcOff + 4);
            uint32_t dst = A.ptr + dstOff;
            i++;
            srcOff += 0x10;
            *(uint32_t *)(dst + 0) = *(uint32_t *)(src + 0);
            dstOff += 0xc;
            *(uint32_t *)(dst + 4) = *(uint32_t *)(src + 4);
            *(uint32_t *)(dst + 8) = *(uint32_t *)(src + 8);
        }
    }

    CALL_THIS(AT_Sort_GetComparer, (void *)self, param_3, (uint32_t)&param_5);

    sel = param_3 - 1u;
    val = ExtractAt(sel, A.ptr);
    if (val == param_4) {
        A.tag = ADDR(AutoArray_Vtable);
        CALL(AutoArray_Free, (void *)&A);
        return 0;
    }

    idx = 0;
    pos = 1;
    for (;;) {
        uint32_t beg = *(uint32_t *)(vecp + 4);
        if (beg == 0) count = 0;
        else count = (int32_t)(*(uint32_t *)(vecp + 8) - beg) >> 4;
        if (pos >= count) break;

        for (;;) {
            uint32_t beg2 = *(uint32_t *)(vecp + 4);
            if (beg2 == 0) count = 0;
            else count = (int32_t)(*(uint32_t *)(vecp + 8) - beg2) >> 4;
            if (pos >= count) break;
            if ((uint32_t)CALL_CDECL(param_5,
                    A.ptr + (uint32_t)idx * 12u,
                    A.ptr + (uint32_t)pos * 12u) != 0)
                break;
            pos++;
        }

        val = ExtractAt(sel, A.ptr + (uint32_t)pos * 12u);
        if (val == param_4) break;
        idx = pos;
        pos++;
    }

    {
        uint32_t b = A.ptr;
        A.tag = ADDR(AutoArray_Vtable);
        if (b != 0 && A.owned != 0) {
            CALL(Mem_Free, b);
        }
    }
    return pos;
}
