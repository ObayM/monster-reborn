#include "../decomp.h"

/* ensures the object for slot param_2 exists, then configures it */
GAME_FN(0x4642b0, THISCALL, uint32_t, DeckTable_ShowNewBadge, (void *self, int32_t param_2))
{
    uint32_t off = (uint32_t)param_2 << 4;
    char *arr = (char *)FIELD(uint32_t, self, 0xa6c);
    char *entry = arr + off;
    uint32_t existing = FIELD(uint32_t, entry, 4);

    if (existing != 0)
        return existing;

    char *obj = (char *)CALL(Mem_Alloc, 0xe0);
    if (obj != 0) {
        CALL(ScreenObject_Construct, obj, 1);
        CALL(SharedRef_ConstructBadge, obj + 0x10, 0, 0);
        FIELD(uint32_t, obj, 0x24) = 0;
        FIELD(uint32_t, obj, 0x28) = 1;
        FIELD(uint32_t, obj, 0x2c) = 0;
        FIELD(uint32_t, obj, 0x30) = 0;
        FIELD(uint32_t, obj, 0x40) = 0;
        FIELD(uint32_t, obj, 0x44) = 0;
        CALL(Surface_Construct, obj + 0x48);
        FIELD(uint8_t, obj, 0xc8) = 1;
        FIELD(uint32_t, obj, 0xdc) = 0xffffffff;
        FIELD(uint32_t, obj, 0x00) = ADDR(NewBadge_Vtable);
        FIELD(uint32_t, obj, 0xd8) = 0;
        FIELD(uint32_t, obj, 0xd4) = 0;
    }

    {
        uint32_t vtbl = FIELD(uint32_t, entry, 0);
        CALL_THIS(FIELD(uint32_t, (void *)vtbl, 4), entry);
    }

    if (obj != 0) {
        FIELD(uint32_t, entry, 4) = (uint32_t)obj;
        FIELD(uint32_t, entry, 0xc) = (uint32_t)entry;
        FIELD(uint32_t, entry, 0x8) = (uint32_t)entry;
    }

    char *o = (char *)FIELD(uint32_t, entry, 4);
    FIELD(uint32_t, o, 0x20) = (uint32_t)((char *)self + 0x114);
    CALL(NewBadge_SetAnimation, o, 0x13, 5, 5, 4, 0, 0);

    {
        uint32_t g694 = GAME_VAR(uint32_t, 0x5db694);
        uint32_t g690 = GAME_VAR(uint32_t, 0x5db690);
        FIELD(uint32_t, o, 0x0c) = 0x835;
        FIELD(uint32_t, o, 0xd4) = g690 - 3;
        FIELD(uint32_t, o, 0xd8) = g694 + (uint32_t)param_2 * 55u + 0xfu;
        FIELD(uint32_t, o, 0xdc) = (uint32_t)param_2;
    }

    {
        uint32_t v = GAME_VAR(uint32_t, 0x5ebf14);
        if (v == 0xffffffff)
            return v;
        FIELD(uint32_t, o, 0x38) = v;
        FIELD(uint32_t, o, 0x30) = NewBadge_Frame;
        uint32_t w = GAME_VAR(uint32_t, 0x5ebf18);
        FIELD(uint32_t, o, 0x44) = w;
        return w;
    }
}
