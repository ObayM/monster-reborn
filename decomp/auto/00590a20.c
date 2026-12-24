#include "../decomp.h"

typedef struct StateArg590a20 StateArg590a20;
struct StateArg590a20 {
    uint16_t w0;     /* 0x00 */
    uint16_t w1;     /* 0x02 */
    uint8_t flags;   /* 0x04 */
};
_Static_assert(offsetof(StateArg590a20, w0) == 0 &&
               offsetof(StateArg590a20, w1) == 2 &&
               offsetof(StateArg590a20, flags) == 4, "StateArg590a20");

/* advances the global state machine for states 0x7c through 0x80 */
GAME_FN(0x590a20, CDECLCALL, uint32_t, sub_590a20, (StateArg590a20 *p)) {
    if ((p->flags & 4) != 0) {
        return 0;
    }

    uint32_t state = GAME_VAR(uint8_t, 0xa55c8a);
    uint32_t bit = (uint32_t)p->w1 & 1u;

    switch (state) {
    case 0x7c:
    case 0x7d: {
        uint32_t flags = GAME_VAR(uint8_t, 0xa54e5c);
        if (((((flags >> 1) & 3u) >> bit) & 1u) == 0) {
            CALL_CDECL(0x40ccb0, (state == 0x7c) + 1);
        } else {
            CALL_CDECL(0x5af5a0, bit, (uint32_t)p->w0, 0);
        }
        uint32_t uVar3 = CALL_CDECL(0x40cab0);
        CALL_CDECL(0x575d50, p, (uint32_t)p->flags & 1u, uVar3);
        return (uint32_t)(uint16_t)((int32_t)GAME_VAR(uint8_t, 0xa55c8a) - 1);
    }
    case 0x7e: {
        uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)p->w0, 0);
        CALL_CDECL(0x40c940, bit, 8, r & 0xffffu);
        return 0x7d;
    }
    case 0x7f: {
        uint32_t flags = GAME_VAR(uint8_t, 0xa54e5c);
        if (((((flags >> 1) & 3u) >> bit) & 1u) == 0) {
            CALL_CDECL(0x5bf800, 0x58);
            return 0x7e;
        }
        return 0x7d;
    }
    case 0x80: {
        int32_t iVar2 = (int32_t)CALL_CDECL(0x599e30, bit, 0x5f4, 0);
        uint32_t tmp = (uint32_t)(1 < iVar2) - 1u;
        return ((tmp & 0xff81u) + 0x7fu) & 0xffffu;
    }
    default:
        return 0;
    }
}
