#include "../decomp.h"

typedef struct {
    uint16_t id;      /* 0x00 */
    uint16_t flags;   /* 0x02 */
    uint8_t  flags4;  /* 0x04 */
} UnitState;
_Static_assert(offsetof(UnitState, id) == 0 && offsetof(UnitState, flags) == 2 && offsetof(UnitState, flags4) == 4, "UnitState");

/* validates a unit descriptor against the side/slot tables and dispatches a mode-specific action */
GAME_FN(0x58b9a0, CDECLCALL, uint16_t, Unit_CheckAndDispatch, (UnitState *p)) {
    uint32_t f, side, idx, off, r;

    if (p->flags4 & 4) {
        return 0;
    }
    f = p->flags;
    side = f & 1;
    idx = (f >> 1) & 0x1f;
    off = side * 0xd44u + idx * 0x90u;

    if ((*(uint32_t *)(uintptr_t)(Place_Card + off) & 0xfffu) != (uint32_t)p->id) {
        return 0;
    }
    if ((f & 0x3000u) != 0x1000u) {
        return 0;
    }

    switch (*(uint8_t *)(uintptr_t)0xa55c8au) {
    case 0x7f: {
        uint32_t other = 1 - side;
        uint32_t n = (uint32_t)*(uint16_t *)(uintptr_t)(Place_Value + off) + 1;
        uint32_t lim = (uint32_t)*(uint8_t *)(uintptr_t)(Player_HandCount + other * 0xd44u);
        if (n >= lim) {
            n = lim;
        }
        r = CALL(Question_Discard, other, n, 0, 1);
        return r & 0xffff0000u;
    }
    case 0x80:
        r = CALL(Place_ChangeFlag, side, idx, 4, 0);
        return (r & 0xffff0000u) | 0x7fu;
    default:
        return 0;
    }
}
