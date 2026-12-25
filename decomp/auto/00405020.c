#include "../decomp.h"

/* state-machine step driven by the low 7 bits of Command_State: copies or initialises a 0x90-byte record and updates masks */
GAME_FN(0x405020, CDECLCALL, void, sub_405020, (void)) {
    uint32_t state = GAME_VAR(uint32_t, Command_State) & 0x7fu;
    uint32_t a = (GAME_VAR(uint32_t, Event_Current) & 0xffffu) >> 15;
    uint32_t edi = GAME_VAR(uint32_t, Event_Arg2) & 0xffffu;
    uint32_t ebx = GAME_VAR(uint16_t, Event_Arg1);

    if (state == 0) {
        uint32_t idx = ebx * 0x90u + a * 0xd44u;
        uint16_t slot8[2];
        uint16_t slot4[2];
        uint32_t orig = ORIG_STACK(uint32_t, 0xc);

        uint32_t d = ((orig & 0xffc0u) ^ a) | (((ebx & 0x1fu) | 0x1fe0u) << 1);
        uint16_t d16 = (uint16_t)d;

        uint32_t ch = *(uint8_t *)(Place_Flags + idx);
        uint32_t bl = ebx & 0xffu;
        uint32_t c = (((((ch << 8) | bl) << 6) | a) & 0xffffu);
        uint16_t c16 = (uint16_t)c;

        slot4[0] = c16;
        slot8[0] = d16;
        slot8[0] = (uint16_t)((((uint32_t)slot8[0] ^ (uint32_t)slot4[0]) & 0x3fffu) ^ (uint32_t)slot4[0]);

        uint32_t arg1 = *(uint16_t *)(Place_Card + idx) & 0xfffu;
        CALL(sub_40ce10, arg1, slot4, slot8);

        {
            uint32_t s = GAME_VAR(uint32_t, Command_State);
            s ^= ((s + 1u) ^ s) & 0x7fu;
            GAME_VAR(uint32_t, Command_State) = s;
        }
    } else if (state == 1) {
        uint32_t idx, src, dst;
        CALL(Place_DropLinks, a, ebx);

        idx = ebx * 0x90u + a * 0xd44u;
        src = Place_Card + idx;
        dst = Battle_AttackerCard + edi * 0x90u;

        CALL(MemCopy, dst, src, 0x90);
        CALL(MemZero, src, 0x90);

        GAME_VAR(uint32_t, Place_Leaving) &= ~(1u << (((a << 4) + ebx) & 31u));
        GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
    }
}
