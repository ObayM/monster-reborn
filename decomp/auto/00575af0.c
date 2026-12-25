#include "../decomp.h"

/* Card event handler: calls Card_Banish when Field_CountActiveBoth(0x453) is nonzero, otherwise logs the event and fires follow-up calls */
GAME_FN(0x575af0, CDECLCALL, void, sub_575af0, (uint32_t p1, uint32_t *p2, uint32_t p3)) {
    uint32_t odd = p3 & 1;
    uint32_t v, bit, idx, id, a2;

    if (CALL(Field_CountActiveBoth, 0x453) != 0) {
        CALL(Card_Banish, p1, p2, p3);
        return;
    }
    v = *p2;
    bit = (v >> 12) & 1;
    idx = (uint32_t)(uint8_t)((((v >> 24) & 0x7f) << 1) + bit);
    a2 = (idx << 8) | ((p1 & 1) | 0x16);
    CALL(Event_Post, 0x8e, a2, bit | 0x11c, p3);

    id = CALL(Card_Kind, (uint32_t)(*(uint16_t *)p2 & 0xfff)) & 0xffff;

    int doit = 0;
    if (id > 0x215) {
        if (id == 0x412 || id == 0x4da) doit = 1;
    } else if (id == 0x215 || id == 0x1ce) {
        if (odd != 0 && ((*p2 >> 12) & 1) == p1) doit = 1;
    } else if (id == 0x1de) {
        doit = 1;
    }
    if (doit) {
        v = *p2;
        uint32_t a1 = ((v & 0xfffff7c9u) << 0x13) | (v & 0xfff) | 0x3e4e0000u;
        uint32_t b = ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2;
        CALL(Effect_Queue, a1, b, 0);
    }

    CALL(sub_59d6e0, (*p2 >> 12) & 1, 1);

    v = *p2;
    uint32_t e = (((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) & 0xffff;
    uint32_t c = GAME_VAR(uint8_t, Duel_Phase) & 1;
    CALL(Trigger_Post, c, 0x1f, e | ((odd != 0 ? 1u : 0u) << 16));
}
