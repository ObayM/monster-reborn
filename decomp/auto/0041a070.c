#include "../decomp.h"

/* draws a card's icon/overlay sprites using the surface manager at CardView_Icons */
GAME_FN(0x41a070, THISCALL, void, CardView_DrawTurnCounter, (char *self, uint32_t *param)) {
    uint32_t cx = *(uint16_t *)(self + 0x24);
    uint32_t idx = (((cx >> 6) & 0xff) + ((cx >> 1) & 0x1f)) * 0x90 + (cx & 1) * 0xd44;
    int32_t tile = (FIELD(uint8_t, (char *)ADDR(Place_Flags), idx) >> 2) & 0xf;
    int32_t flip = ((~Duel_Seats) & 1) ^ ((~cx) & 1);
    int32_t e = CardArt_MiniWidth;
    int32_t edi = (1 - flip * 2) * (CardArt_MiniHeight / 2 - 5) + FIELD(int32_t, self, 0x34);
    int32_t a, b, c, d, esi, cell;
    int32_t rect[4];
    uint32_t *g, *obj;

    c = tile;
    if (tile == 0 && FIELD(int32_t, self, 0x18) != 3) return;

    g = GAME_VAR(uint32_t *, ADDR(CardView_Icons));
    a = 6;
    obj = FIELD(uint32_t *, g, 0x50);
    CALL_THIS(((uint32_t *)obj[0])[0], obj, (uint32_t)&a);
    CALL_THIS(((uint32_t *)g[0])[2], g, a, -1);
    FIELD(uint32_t *, g, 0x28)[a] = 0;
    obj = (uint32_t *)FIELD(uint32_t *, g, 0x60)[a * 2 + 1];
    CALL_THIS(((uint32_t *)obj[0])[14], obj, (uint32_t)&b, (uint32_t)&d);

    g = GAME_VAR(uint32_t *, ADDR(CardView_Icons));
    b = b / FIELD(int32_t, FIELD(char *, g, 8), 0x34);
    if (FIELD(int32_t, self, 0x18) == 3 && FIELD(int32_t, self, 0x1c) < 0x100) {
        int32_t v = FIELD(int32_t, self, 0x1c);
        cell = ((v + ((v >> 31) & 0x3f)) >> 6) + 2;
    } else {
        cell = (int32_t)((Game_FrameCount >> 4) % 3);
    }
    esi = FIELD(int32_t, self, 0x30);
    rect[0] = cell * b;
    rect[3] = d;
    rect[2] = (cell + 1) * b;
    rect[1] = 0;
    esi -= e / 2;
    a = 6;
    obj = FIELD(uint32_t *, g, 0x50);
    CALL_THIS(((uint32_t *)obj[0])[0], obj, (uint32_t)&a);
    CALL_THIS(((uint32_t *)g[0])[2], g, a, -1);
    FIELD(uint32_t *, g, 0x28)[a] = 0;
    e = (int32_t)param[0];
    CALL_THIS(((uint32_t *)e)[0x4c / 4], param,
              FIELD(uint32_t *, g, 0x60)[a * 2 + 1],
              esi, edi - (d + 1) / 2, (uint32_t)rect, 0, 0);

    esi += b;
    FIELD(uint32_t, self, 0xb0) = CALL(ImageList_Get, (uint32_t)NumberFont_Pictures, 8);
    {
        uint32_t t = FIELD(uint32_t, FIELD(char *, GAME_VAR(char *, ADDR(NumberFont_Pictures)), 8), 0x44);
        FIELD(uint32_t, self, 0xb4) = t;
        if (t == 0) t = 10;
        FIELD(uint32_t, self, 0xb4) = t;
    }
    CALL(NumberFont_DrawCentered, (uint32_t)(self + 0xac), (uint32_t)param, esi + 6, edi, c, 0, 0);

    if (FIELD(int32_t, self, 0x18) == 3 && FIELD(int32_t, self, 0x1c) >= 0x100) {
        uint32_t *g2 = GAME_VAR(uint32_t *, ADDR(CardView_Icons));
        uint32_t k;
        int32_t cw;
        a = 7;
        obj = FIELD(uint32_t *, g2, 0x50);
        CALL_THIS(((uint32_t *)obj[0])[0], obj, (uint32_t)&a);
        CALL_THIS(((uint32_t *)g2[0])[2], g2, a, -1);
        FIELD(uint32_t *, g2, 0x28)[a] = 0;
        obj = (uint32_t *)FIELD(uint32_t *, g2, 0x60)[a * 2 + 1];
        CALL_THIS(((uint32_t *)obj[0])[14], obj, (uint32_t)&c, (uint32_t)&e);

        g2 = GAME_VAR(uint32_t *, ADDR(CardView_Icons));
        a = 7;
        cw = c / FIELD(int32_t, FIELD(char *, g2, 8), 0x3c);
        k = ((uint32_t)(-FIELD(int32_t, self, 0x1c)) >> 4) & 7;
        /* arithmetic shift of negated value, masked to 3 bits: same low bits */
        k = (uint32_t)((-FIELD(int32_t, self, 0x1c)) >> 4) & 7;
        c = cw;
        rect[0] = (int32_t)k * cw;
        rect[1] = 0;
        rect[2] = (int32_t)(k + 1) * cw;
        rect[3] = e;
        obj = FIELD(uint32_t *, g2, 0x50);
        CALL_THIS(((uint32_t *)obj[0])[0], obj, (uint32_t)&a);
        CALL_THIS(((uint32_t *)g2[0])[2], g2, a, -1);
        FIELD(uint32_t *, g2, 0x28)[a] = 0;
        edi -= e / 2;
        esi -= c / 2;
        esi += 6;
        CALL_THIS(((uint32_t *)param[0])[0x4c / 4], param,
                  FIELD(uint32_t *, g2, 0x60)[a * 2 + 1],
                  esi, edi, (uint32_t)rect, 0, 0);
    }
}
