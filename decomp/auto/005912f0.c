#include "../decomp.h"

/* Checks the object's state/table entry, runs the action and posts events (returns 0 in AX) */
GAME_FN(0x5912f0, CDECLCALL, uint16_t, sub_5912f0, (uint8_t *p)) {
    if (p[4] & 4) {
        return 0;
    }
    if (CALL(Effect_TargetIsThere, (uint32_t)p, 0, 0) == 0) {
        return 0;
    }

    uint32_t t = CALL(Effect_GetTarget, (uint32_t)p, 0);
    uint32_t b7 = t & 0xff;
    uint32_t b5 = (t >> 8) & 0xff;
    uint32_t b4 = b7 & 1;

    uint32_t idx = 0x90u * b5 + 0xd44u * b4;
    *(uint32_t *)((uint8_t *)guest_frame() + 0xc) = idx;

    uint32_t bx = (uint32_t)*(uint16_t *)(uintptr_t)(Place_Card + idx) & 0xfffu;
    if (bx != 0 && (*(uint8_t *)(uintptr_t)(Place_Flags + idx) & 2) == 0) {
        CALL(Place_TurnOverBy, (uint32_t)p, b7, b5, 0);
        CALL(Event_ShowFlip, b7, bx);

        uint32_t w2 = (uint32_t)*(uint16_t *)(p + 2);
        uint32_t ev1 = (uint32_t)((uint16_t)(w2 << 15) | 0xf1u);
        CALL(Event_Post, ev1, 0xf, 0, 0);

        uint32_t v = CALL(Card_Type, bx);
        if ((uint16_t)v == 0x15 && (p[4] & 0x10) == 0) {
            uint32_t bx16 = bx & 0xffff;
            *(uint32_t *)((uint8_t *)guest_frame() + 4) = bx16;
            if (CALL(Place_CanUseSet, b7, b5, bx16) == 0) {
                CALL(Place_DestroyBy, (uint32_t)p, b7, b5);
            } else {
                CALL(Event_ShowEffect, b7, bx, b5);
                uint32_t d = *(uint32_t *)(uintptr_t)(Place_Card + idx);
                uint32_t B = ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2;
                uint32_t A = (((b5 & 0x1f) | (b7 << 15)) << 16) | bx16;
                CALL(Effect_QueueAlways, A, B);
            }
        } else {
            CALL(Place_TurnOverBy, (uint32_t)p, b7, b5, 0);
        }
    }

    uint32_t word = (uint32_t)*(uint16_t *)(p + 2);
    uint32_t row = word & 1;
    uint32_t col = (word >> 1) & 0x1f;
    uint32_t idx2 = 0x90u * col + 0xd44u * row;
    uint32_t e = *(uint32_t *)(uintptr_t)(Place_Card + idx2);
    if ((e & 0xfff) != 0) {
        CALL(Place_ReturnToDeckBy, (uint32_t)p, row, col);
        uint32_t ev2 = ((((e >> 12) & 1) != 0) ? 0x8000u : 0u) | 0x60u;
        CALL(Event_Post, ev2, 1, 0, 0);
    }
    return 0;
}
