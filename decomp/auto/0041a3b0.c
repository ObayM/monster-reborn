#include "../decomp.h"

/* Draws a card-level/attribute icon pair (and extra frame) plus a text label for a card slot */
static int32_t Pick_41a3b0(uint8_t *G, int32_t kind) {
    int32_t idx = kind;
    void *o = FIELD(void *, G, 0x50);
    CALL_THIS(FIELD(uint32_t, FIELD(void *, o, 0), 0), o, &idx);
    CALL_THIS(FIELD(uint32_t, FIELD(void *, G, 0), 8), G, idx, -1);
    FIELD(uint32_t, FIELD(void *, G, 0x28), idx * 4) = 0;
    return idx;
}

GAME_FN(0x41a3b0, THISCALL, void, CardView_DrawCounterBadge, (uint8_t *self, void *p)) {
    uint16_t v = FIELD(uint16_t, self, 0x24);
    if ((uint8_t)(v & 0x3e) >= 10) return;

    int32_t d4 = CardArt_MiniWidth;
    int32_t d8 = CardArt_MiniHeight;
    uint32_t di = *(uint16_t *)(ADDR(Place_Flags) + (((v >> 6) & 0xff) + ((v >> 1) & 0x1f)) * 0x90 + (v & 1) * 0xd44);
    uint32_t flag = (((uint32_t)~Duel_Seats) & 1) ^ (((uint32_t)~(uint32_t)v) & 1);
    int32_t y = (1 - (int32_t)(flag * 2)) * (d8 / 2 - 5) + FIELD(int32_t, self, 0x34);
    int32_t count = (di >> 6) & 7;
    if (count == 0 && FIELD(int32_t, self, 0x18) != 4) return;

    uint8_t *G = GAME_VAR(uint8_t *, ADDR(CardView_Icons));
    int32_t idx = Pick_41a3b0(G, 8);
    void *surf = FIELD(void *, FIELD(void *, G, 0x60), idx * 8 + 4);
    int32_t w, h;
    CALL_THIS(FIELD(uint32_t, FIELD(void *, surf, 0), 0x38), surf, &w, &h);
    G = GAME_VAR(uint8_t *, ADDR(CardView_Icons));
    int32_t fw = w / FIELD(int32_t, FIELD(void *, G, 8), 0x44);
    int32_t t;
    if (FIELD(int32_t, self, 0x18) == 4 && FIELD(int32_t, self, 0x1c) < 0x100) {
        int32_t n = FIELD(int32_t, self, 0x1c);
        t = (n + ((n >> 31) & 0x3f)) >> 6;
    } else {
        t = 0;
    }
    int32_t rect[4];
    rect[0] = t * fw;
    rect[1] = 0;
    rect[2] = (t + 1) * fw;
    rect[3] = h;
    int32_t x = d4 / 2 + FIELD(int32_t, self, 0x30) - 3;
    idx = Pick_41a3b0(G, 8);
    surf = FIELD(void *, FIELD(void *, G, 0x60), idx * 8 + 4);
    CALL_THIS(FIELD(uint32_t, FIELD(void *, p, 0), 0x4c), p, surf, x - fw - 8, y - h / 2, rect, 0, 0);

    uint8_t *tx = self + 0xac;
    uint8_t *obj = GAME_VAR(uint8_t *, ADDR(NumberFont_Pictures));
    FIELD(uint32_t, tx, 4) = CALL(ImageList_Get, obj, 8);
    obj = GAME_VAR(uint8_t *, ADDR(NumberFont_Pictures));
    int32_t e = FIELD(int32_t, FIELD(void *, obj, 8), 0x44);
    FIELD(int32_t, tx, 8) = e;
    if (e == 0) e = 10;
    FIELD(int32_t, tx, 8) = e;

    int32_t tw = (int32_t)CALL(NumberFont_GetHeight, tx);
    CALL_FAST(AT_NumberFont_Draw, tx, p, p, x, y - tw / 2, count, 0, 0);

    if (FIELD(int32_t, self, 0x18) != 4) return;
    if (FIELD(int32_t, self, 0x1c) < 0x100) return;

    G = GAME_VAR(uint8_t *, ADDR(CardView_Icons));
    idx = Pick_41a3b0(G, 9);
    surf = FIELD(void *, FIELD(void *, G, 0x60), idx * 8 + 4);
    int32_t w2, h2;
    CALL_THIS(FIELD(uint32_t, FIELD(void *, surf, 0), 0x38), surf, &w2, &h2);
    G = GAME_VAR(uint8_t *, ADDR(CardView_Icons));
    int32_t fw2 = w2 / FIELD(int32_t, FIELD(void *, G, 8), 0x4c);
    int32_t k = ((-FIELD(int32_t, self, 0x1c)) >> 4) & 7;
    int32_t rect2[4];
    rect2[0] = k * fw2;
    rect2[1] = 0;
    rect2[2] = (k + 1) * fw2;
    rect2[3] = h2;
    idx = Pick_41a3b0(G, 9);
    int32_t y3 = y - h2 / 2;
    int32_t x3 = x - fw2 / 2 - 4;
    surf = FIELD(void *, FIELD(void *, G, 0x60), idx * 8 + 4);
    CALL_THIS(FIELD(uint32_t, FIELD(void *, p, 0), 0x4c), p, surf, x3, y3, rect2, 0, 0);
}
