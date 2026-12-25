#include "../decomp.h"

/* constructor: installs vtable, clears and resizes a global 20-byte-element vector to 16,
   bumps a global refcount, and registers the object with a manager */
GAME_FN(0x5481c0, THISCALL, uint32_t, PadList_Construct, (uint32_t *self))
{
    uint32_t end_val, old_begin, new_begin, q;
    uint8_t buf[0x14] = { 0 };   /* never set in the original */
    uint32_t do_insert = 0;

    self[0] = ADDR(PadList_Vtable);

    end_val = Pad_DevicesEnd;
    old_begin = Pad_Devices;
    /* original has a rep-movsd element shift loop here whose source equals its limit (never runs) */

    CALL_FAST(AT_Vector8_DestroyNothing, 0xa3ee10, end_val, old_begin, end_val);

    new_begin = Pad_Devices;
    Pad_DevicesEnd = old_begin;

    if (new_begin == 0) {
        q = 0;
        do_insert = 1;
    } else {
        q = (uint32_t)((int32_t)(old_begin - new_begin) / 20);
        if (q >= 0x10u) {
            uint32_t r = CALL_FAST(AT_DeviceVector_Count, 0xa3ee10, q);
            if (r > 0x10u) {
                uint32_t b2 = Pad_Devices + 0x140;
                CALL_FAST(AT_DeviceVector_Erase, 0xa3ee10, b2, b2, Pad_DevicesEnd);
            }
        } else {
            do_insert = 1;
        }
    }

    if (do_insert) {
        CALL_FAST(AT_DeviceVector_Insert, 0xa3ee10, q, old_begin, 0x10u - q, (uint32_t)(uintptr_t)buf);
    }

    {
        uint32_t a = Pad_Devices;
        uint32_t e = Pad_DevicesEnd;
        while (a != e) {
            *(uint8_t *)(a + 0x10) = 0;
            a += 0x14;
            e = Pad_DevicesEnd;
        }
    }

    *(uint8_t *)((uint8_t *)self + 4) = 0;

    {
        uint32_t old = DirectInput_Users;
        Pad_DeviceCount = 0;
        DirectInput_Users = old + 1;
        if (old == 0) {
            CALL(DirectInput_Recreate, 0x5f6d48);
        }
    }

    {
        uint32_t holder = DirectInput_Object;
        uint32_t obj = *(uint32_t *)(holder + 8);
        if (obj != 0) {
            uint32_t vtbl = *(uint32_t *)obj;
            uint32_t target = *(uint32_t *)(vtbl + 0x10);
            CALL_STD(target, obj, 4, AT_PadList_AddDevice, (uint32_t)self, 1);
            *(uint8_t *)((uint8_t *)self + 4) = 1;
        }
    }

    return (uint32_t)self;
}
