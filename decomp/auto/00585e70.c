#include "../decomp.h"

/* Checks an object flag and generated tile id, then triggers the associated sound/event sequence. */
GAME_FN(0x585e70, CDECLCALL, uint16_t, sub_585e70, (uint8_t *base)) {
    if (*(uint8_t *)(base + 4) & 4u) {
        return 0;
    }

    uint8_t *card = base;
    if (CALL(sub_583470, card, 0, &base) == 0) {   /* the argument's slot gets the result */
        return 0;
    }

    uint32_t v = (uint32_t)base;
    uint32_t low = v & 0xffu;
    uint32_t mid = (v >> 8) & 0xffu;
    uint32_t idx = mid * 0x90u + (low & 1u) * 0xd44u;

    uint32_t word = (uint32_t)(*(uint16_t *)((uint8_t *)Place_Card + idx)) & 0xfffu;
    if (word == 0) {
        return 0;
    }
    if (low == (uint32_t)(*(uint8_t *)(card + 2) & 1u)) {
        return 0;
    }
    if (*(uint8_t *)((uint8_t *)Place_Flags + idx) & 2u) {
        return 0;
    }

    CALL(sub_575160, low, mid, 1);
    CALL(sub_578430, low, word);
    CALL(Event_Post_5b9170, (low != 0) ? 0x80f1u : 0x00f1u, 0xfu, 0, 0);
    uint32_t r4 = CALL(sub_575160, low, mid, 0);

    uint32_t field = (uint32_t)*(uint16_t *)(card + 2);
    uint32_t ecx = ((field & 0xffu) >> 1) & 0x1fu;
    uint32_t eax = (r4 & 0xffff0000u) | field;
    uint32_t event_arg = (eax << 15) | 0x94u;

    uint32_t r5 = CALL(Event_Post_5b9170, event_arg, ecx, 0, 0);
    return r5 & 0xffff0000u;
}
