#include "../decomp.h"

typedef struct EventSource_591210 {
    uint16_t value;   /* 0x00 */
    uint8_t mode;     /* 0x02 */
    uint8_t pad03;    /* 0x03 */
    uint8_t flags;    /* 0x04 */
} EventSource_591210;
_Static_assert(offsetof(EventSource_591210, value) == 0 &&
               offsetof(EventSource_591210, mode) == 2 &&
               offsetof(EventSource_591210, flags) == 4,
               "EventSource_591210");

/* checks a state table and queues an event with derived parameters when active */
GAME_FN(0x591210, CDECLCALL, uint16_t, sub_591210, (EventSource_591210 *src)) {
    uint32_t r;
    uint32_t idx;
    uint32_t firstArg;
    uint32_t ret;
    uint32_t p2;
    uint32_t p4;

    if ((src->flags & 4) != 0) {
        return 0;
    }
    if (CALL(Effect_TargetIsThere, src, 0, 0) == 0) {
        return 0;
    }

    r = CALL(Effect_GetTarget, src, 0);
    idx = (r & 1u) * 0xd44u + ((r >> 8) & 0xffu) * 0x90u;

    if ((FIELD(uint8_t, (void *)Place_Flags, idx) & 2) == 0) {
        return 0;
    }
    if ((FIELD(uint32_t, (void *)Place_Card, idx) & 0xfffu) == 0) {
        return 0;
    }

    firstArg = (uint32_t)src->mode & 1u;
    ret = CALL(Grave_CountMonsters, firstArg);

    p2 = (ret & 0xffff0000u) | (uint32_t)src->value;
    p4 = ((ret & 0xffu) << 8) | 0xcu;

    firstArg = (uint32_t)src->mode & 1u;
    CALL(Event_AddLink, firstArg, p2, r, p4);

    return 0;
}
