#include "../decomp.h"

/* periodic update: advances a phase or polls queued objects and clears a flag when done */
GAME_FN(0x4089c0, CDECLCALL, uint32_t, Command_PlayReaction, (void)) {
    if ((Command_State & 0x7f) == 0) {
        uint32_t arg = (Event_Current & 0xffff) >> 15;
        CALL(Reaction_PlayLine02, arg);

        uint32_t v = Command_State;
        uint32_t flip = ((v + 1) ^ v) & 0x7f;
        v ^= flip;
        Command_State = v;
        return v;
    }

    uint32_t base = (uint32_t)DuelField_Instance;
    uint32_t p = *(uint32_t *)(base + 0x132c);
    if (p != *(uint32_t *)(base + 0x1330)) {
        do {
            uint32_t obj = *(uint32_t *)(p + 4);
            uint32_t vtbl = *(uint32_t *)obj;
            uint32_t fn = *(uint32_t *)(vtbl + 4);
            uint32_t r = CALL_THIS(fn, obj);
            if ((uint8_t)r != 0)
                return r;
            p += 0x10;
        } while (p != *(uint32_t *)(base + 0x1330));
    }

    uint32_t v = Command_State;
    v &= 0xffffbfff;
    Command_State = v;
    return v;
}
