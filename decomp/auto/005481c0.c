#include "../types/direct_input.h"

/* constructor: installs the vtable, grows the shared 20-byte-element device vector to 16,
   clears the new slots, and registers with DirectInput, enumerating its devices */
GAME_FN(0x5481c0, THISCALL, uint32_t, PadList_Construct, (uint32_t *self))
{
    uint8_t blank[0x14] = { 0 };   /* never set in the original */
    uint32_t old_end, old_first, new_first, insert_at;
    int need_insert;

    self[0] = ADDR(PadList_Vtable);

    old_end = Pad_DevicesEnd;
    old_first = Pad_Devices;
    /* original has a rep-movsd element shift loop here whose source equals its limit (never runs) */
    CALL_FAST(AT_Vector8_DestroyNothing, ADDR(Pad_DeviceVector), old_end, old_first, old_end);

    new_first = Pad_Devices;
    Pad_DevicesEnd = old_first;

    need_insert = 1;
    insert_at = 0;
    if (new_first != 0) {
        insert_at = (uint32_t)((int32_t)(old_first - new_first) / 20);
        if (insert_at >= 16) {
            need_insert = 0;
            if (CALL_FAST(AT_DeviceVector_Count, ADDR(Pad_DeviceVector), insert_at) > 16) {
                uint32_t erase_first = Pad_Devices + 0x140;
                CALL_FAST(AT_DeviceVector_Erase, ADDR(Pad_DeviceVector), erase_first, erase_first, Pad_DevicesEnd);
            }
        }
    }

    if (need_insert) {
        CALL_FAST(AT_DeviceVector_Insert, ADDR(Pad_DeviceVector), insert_at, old_first, 16 - insert_at, (uint32_t)(uintptr_t)blank);
    }

    {
        uint32_t element = Pad_Devices;
        uint32_t end = Pad_DevicesEnd;
        while (element != end) {
            *(uint8_t *)(element + 0x10) = 0;
            element += 0x14;
            end = Pad_DevicesEnd;
        }
    }

    FIELD(uint8_t, self, 4) = 0;

    {
        uint32_t users = DirectInput_Users;
        Pad_DeviceCount = 0;
        DirectInput_Users = users + 1;
        if (users == 0) {
            CALL(DirectInput_Recreate, ADDR(DirectInput_Owned));
        }
    }

    {
        struct DirectInput *input = (struct DirectInput *)(uintptr_t)DirectInput_Object;
        uint32_t com = input->version5;
        if (com != 0) {
            /* IDirectInput::EnumDevices(4 = game controllers, callback, this, flags) */
            CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 0x10), com, 4, AT_PadList_AddDevice, (uint32_t)self, 1);
            FIELD(uint8_t, self, 4) = 1;
        }
    }

    return (uint32_t)self;
}
