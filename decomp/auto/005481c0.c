#include "../decomp.h"

/* constructor: installs vtable, clears and resizes a global 20-byte-element vector to 16,
   bumps a global refcount, and registers the object with a manager */
GAME_FN(0x5481c0, THISCALL, uint32_t, sub_5481c0, (uint32_t *self))
{
    uint32_t end_val, old_begin, new_begin, q;
    uint8_t buf[0x14] = { 0 };   /* never set in the original */
    uint32_t do_insert = 0;

    self[0] = 0x5dc960;

    end_val = GAME_VAR(uint32_t, 0xa3ee18);
    old_begin = GAME_VAR(uint32_t, 0xa3ee14);
    /* original has a rep-movsd element shift loop here whose source equals its limit (never runs) */

    CALL_FAST(AT_sub_45c9d0, 0xa3ee10, end_val, old_begin, end_val);

    new_begin = GAME_VAR(uint32_t, 0xa3ee14);
    GAME_VAR(uint32_t, 0xa3ee18) = old_begin;

    if (new_begin == 0) {
        q = 0;
        do_insert = 1;
    } else {
        q = (uint32_t)((int32_t)(old_begin - new_begin) / 20);
        if (q >= 0x10u) {
            uint32_t r = CALL_FAST(AT_List_Count, 0xa3ee10, q);
            if (r > 0x10u) {
                uint32_t b2 = GAME_VAR(uint32_t, 0xa3ee14) + 0x140;
                CALL_FAST(AT_Vector_EraseRange, 0xa3ee10, b2, b2, GAME_VAR(uint32_t, 0xa3ee18));
            }
        } else {
            do_insert = 1;
        }
    }

    if (do_insert) {
        CALL_FAST(AT_Vec20_InsertN, 0xa3ee10, q, old_begin, 0x10u - q, (uint32_t)(uintptr_t)buf);
    }

    {
        uint32_t a = GAME_VAR(uint32_t, 0xa3ee14);
        uint32_t e = GAME_VAR(uint32_t, 0xa3ee18);
        while (a != e) {
            *(uint8_t *)(a + 0x10) = 0;
            a += 0x14;
            e = GAME_VAR(uint32_t, 0xa3ee18);
        }
    }

    *(uint8_t *)((uint8_t *)self + 4) = 0;

    {
        uint32_t old = GAME_VAR(uint32_t, 0x5f6d50);
        GAME_VAR(uint32_t, 0xa3ee2c) = 0;
        GAME_VAR(uint32_t, 0x5f6d50) = old + 1;
        if (old == 0) {
            CALL(LazyRef_Reset, 0x5f6d48);
        }
    }

    {
        uint32_t holder = GAME_VAR(uint32_t, 0x5f6d4c);
        uint32_t obj = *(uint32_t *)(holder + 8);
        if (obj != 0) {
            uint32_t vtbl = *(uint32_t *)obj;
            uint32_t target = *(uint32_t *)(vtbl + 0x10);
            CALL_STD(target, obj, 4, AT_GlobalArray_Add, (uint32_t)self, 1);
            *(uint8_t *)((uint8_t *)self + 4) = 1;
        }
    }

    return (uint32_t)self;
}
