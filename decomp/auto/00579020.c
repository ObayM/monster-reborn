#include "../decomp.h"

/* Scans two per-player card tables, matches each entry against a card id, and posts an event for every hit */
GAME_FN(0x579020, CDECLCALL, void, sub_579020,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint32_t off = (param_1 & 1) * 0xd44;
    uint8_t *base = (uint8_t *)Player_HandCount;
    int hit = 0;
    int i;

    if ((*(uint16_t *)(base + off) & 0xff00) != 0) {
        uint32_t *p = (uint32_t *)(Player_Deck + off);
        int count = (int)(uint32_t)(*(uint16_t *)(base + off) >> 8);
        for (i = 0; i < count; i++, p++) {
            uint32_t id = CALL(Card_FromKind, param_2);
            if (CALL(Card_SameName, *p & 0xfff, id) != 0) {
                if (param_3 == 0 && hit != 0) break;
                hit++;
                uint32_t v = *p;
                uint32_t b12 = (v >> 12) & 1;
                uint32_t hi = ((v >> 24) & 0x7f) * 2 + b12;
                uint32_t a2 = ((hi & 0xff) << 8) | ((param_1 & 1) | 0x1a);
                CALL(Event_Post_5b9170, 0x8e, a2, b12 | 0x11e, (uint32_t)(param_4 != 0));
            }
        }
    }

    if ((*(uint16_t *)(base + off + 2) & 0xff00) != 0) {
        uint32_t *p = (uint32_t *)(Player_Fusion + off);
        int count = (int)(uint32_t)(*(uint16_t *)(base + off + 2) >> 8);
        for (i = 0; i < count; i++, p++) {
            uint32_t id = CALL(Card_FromKind, param_2);
            if (CALL(Card_SameName, *p & 0xfff, id) != 0) {
                if (param_3 == 0 && hit != 0) return;
                hit++;
                uint32_t v = *p;
                uint32_t b12 = (v >> 12) & 1;
                uint32_t hi = ((v >> 24) & 0x7f) * 2 + b12;
                uint32_t a2 = ((hi & 0xff) << 8) | ((param_1 & 1) | 0x18);
                CALL(Event_Post_5b9170, 0x8e, a2, b12 | 0x11e, (uint32_t)(param_4 != 0));
            }
        }
    }
}
