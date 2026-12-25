#include "../decomp.h"

/* Resolves a slot through two manager objects, adjusts two coordinates by offsets from an entry object, then dispatches to a virtual method on the first argument object. */
GAME_FN(0x444540, THISCALL, uint32_t, Match_DrawMark,
        (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5))
{
    uint8_t *base = self + 0x1c;
    int32_t local0 = ORIG_STACK(int32_t, 0x10);
    int32_t local1 = ORIG_STACK(int32_t, 0x14);
    uint32_t slot, obj, vt, fn, arr, entries, entry, entry_vt;
    uint32_t modeobj, mode, ebx, edi_val;

    slot = arg2;
    obj = FIELD(uint32_t, self, 0x6c);
    vt = FIELD(uint32_t, (uint8_t *)obj, 0);
    fn = FIELD(uint32_t, (uint8_t *)vt, 0);
    CALL_THIS(fn, (void *)obj, &slot);

    vt = FIELD(uint32_t, base, 0);
    fn = FIELD(uint32_t, (uint8_t *)vt, 0x8);
    CALL_THIS(fn, base, slot, 0xffffffffu);

    arr = FIELD(uint32_t, base, 0x28);
    FIELD(uint32_t, (uint8_t *)arr, slot * 4) = 0;

    entries = FIELD(uint32_t, base, 0x60);
    entry = FIELD(uint32_t, (uint8_t *)entries, slot * 8 + 4);
    entry_vt = FIELD(uint32_t, (uint8_t *)entry, 0);
    fn = FIELD(uint32_t, (uint8_t *)entry_vt, 0x38);
    CALL_THIS(fn, (void *)entry, &local0, &local1);

    modeobj = FIELD(uint32_t, self, 0x24);
    mode = FIELD(uint32_t, (uint8_t *)modeobj, 4);
    ebx = arg3;
    edi_val = arg4;
    switch (mode) {
    case 0:
        ebx = arg3 - (uint32_t)(local0 >> 1);
        edi_val = arg4 - (uint32_t)(local1 >> 1);
        break;
    case 2:
        ebx = arg3 - (uint32_t)local0;
        break;
    case 3:
        edi_val = arg4 - (uint32_t)local1;
        break;
    case 4:
        ebx = arg3 - (uint32_t)local0;
        edi_val = arg4 - (uint32_t)local1;
        break;
    default:
        break;
    }

    {
        uint32_t slot2 = arg2;
        uint32_t obj2 = FIELD(uint32_t, self, 0x6c);
        uint32_t vt2 = FIELD(uint32_t, (uint8_t *)obj2, 0);
        uint32_t idx, vbase, arr2, ents, oper, arg1vt;

        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt2, 0), (void *)obj2, &slot2);
        idx = slot2;

        vbase = FIELD(uint32_t, base, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vbase, 0x8), base, idx, 0xffffffffu);

        arr2 = FIELD(uint32_t, base, 0x28);
        FIELD(uint32_t, (uint8_t *)arr2, idx * 4) = 0;

        ents = FIELD(uint32_t, base, 0x60);
        oper = FIELD(uint32_t, (uint8_t *)ents, idx * 8 + 4);
        arg1vt = FIELD(uint32_t, (uint8_t *)arg1, 0);

        if (arg5 != 0) {
            return CALL_THIS(FIELD(uint32_t, (uint8_t *)arg1vt, 0xb0), (void *)arg1,
                             oper, ebx, edi_val, arg5, 0, 0, 0);
        }
        return CALL_THIS(FIELD(uint32_t, (uint8_t *)arg1vt, 0x4c), (void *)arg1,
                         oper, ebx, edi_val, 0, 0, 0);
    }
}
