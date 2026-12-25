#include "../decomp.h"

/* eases two rows of 8-byte entries 3/4 toward targets from Hand_GetCardPos, with a selected-entry offset */
static uint32_t ease_toward(uint32_t cur, uint32_t target) {
    uint32_t t = (cur - target) * 3u;
    uint32_t corr = (0u - (t >> 31)) & 3u;
    uint32_t q = t + corr;
    q = (q >> 2) | ((q & 0x80000000u) ? 0xc0000000u : 0u);
    return q + target;
}

GAME_FN(0x45c8b0, CDECLCALL, void, Hand_EaseCardPositions, (void)) {
    uint32_t frame[4] = {0u, 0u, 0u, 0xffffffffu};
    uint32_t sel = 0xffffffffu;
    uint32_t selIdx;
    uint32_t i;
    uint32_t countPtr = ADDR(Hand_CardCount);
    uint32_t arrPtr = ADDR(Hand_PositionsFirst);

    if (Cursor_CardObject != 0) {
        uint16_t *p = (uint16_t *)CALL(CardView_GetSpot, Cursor_CardObject, frame);
        uint16_t v = *p;
        if ((v & 0x3e) == 0x16) {
            sel = (uint32_t)v & 1u;
            frame[3] = ((uint32_t)v >> 6) & 0xffu;
        }
    }

    selIdx = frame[3];
    i = 0;
    do {
        int32_t j = 0;
        if (GAME_VAR(int32_t, countPtr) > 0) {
            do {
                int32_t *e = (int32_t *)(GAME_VAR(uint32_t, arrPtr) + (uint32_t)j * 8u);
                uint64_t r = CALL64(Hand_GetCardPos, i, (uint32_t)j);
                uint32_t x = (uint32_t)r;
                uint32_t y = (uint32_t)(r >> 32);

                if (i == sel && (uint32_t)j == selIdx) {
                    uint32_t b = (~(uint32_t)Duel_Seats) & 1u;
                    y += (sel != b) ? 0xffffffe0u : 0x20u;
                }

                e[0] = (int32_t)ease_toward((uint32_t)e[0], x);
                e[1] = (int32_t)ease_toward((uint32_t)e[1], y);
                j++;
            } while (j < GAME_VAR(int32_t, countPtr));
        }
        arrPtr += 0x10u;
        i++;
        countPtr += 4u;
    } while ((int32_t)arrPtr < 0x5f32cc);
}
