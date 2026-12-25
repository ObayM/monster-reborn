#include "../decomp.h"

static int32_t Cnt_469fc0(uint32_t self, int i) {
    uint32_t b = *(uint32_t *)(self + 0x24 + i * 0x10);
    uint32_t e = *(uint32_t *)(self + 0x28 + i * 0x10);
    if (b == 0) return 0;
    return (int32_t)(e - b) >> 4;
}

static uint32_t Item_469fc0(uint32_t self, int i, int32_t idx) {
    uint32_t b = *(uint32_t *)(self + 0x24 + i * 0x10);
    return *(uint32_t *)(b + idx * 16 + 4);
}

static void Prelude_469fc0(uint32_t self) {
    uint32_t g = (uint32_t)TrunkPanel_Current;
    int32_t cnt;
    uint32_t d;
    CALL(DeckTable_Load, self, 0, 1);
    CALL(TrunkPanel_SortBy, g, *(uint32_t *)(g + 0x114), 0);
    d = (uint32_t)DeckTable_Current;
    if (*(uint32_t *)(d + 0xe4) == 0) cnt = 0;
    else cnt = (int32_t)(*(uint32_t *)(d + 0xe8) - *(uint32_t *)(d + 0xe4)) >> 4;
    if (cnt < 10) {
        int32_t o = cnt << 4;
        do {
            uint32_t b = *(uint32_t *)((uint32_t)DeckTable_Current + 0x54);
            uint32_t p;
            o += 0x10;
            p = *(uint32_t *)(b + o - 0xc);
            *(uint8_t *)(p + 4) = 0;
        } while (o < 0xa0);
    }
}

static int AllIdle_469fc0(uint32_t self) {
    int ok = 1;
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < Cnt_469fc0(self, i); j++) {
            uint32_t obj = Item_469fc0(self, i, j);
            uint32_t fn = *(uint32_t *)(*(uint32_t *)obj + 4);
            if ((uint8_t)CALL_THIS(fn, obj) != 0) ok = 0;
        }
    }
    return ok;
}

/* state machine step for a three-row card layout animation (state at +0x1ac) */
GAME_FN(0x469fc0, THISCALL, void, DeckTable_StepAnimation, (uint32_t self)) {
    int32_t state = *(int32_t *)(self + 0x1ac);
    int32_t i, j;
    switch (state) {
    case 1:
        for (i = 0; i < 3; i++) {
            int32_t l = GAME_VAR(int32_t, ADDR(DeckTable_RowRects) + i * 0x10);
            int32_t t = GAME_VAR(int32_t, 0x5db664 + i * 0x10);
            int32_t r = GAME_VAR(int32_t, 0x5db668 + i * 0x10);
            int32_t b = GAME_VAR(int32_t, 0x5db66c + i * 0x10);
            for (j = 0; j < Cnt_469fc0(self, i); j++) {
                uint32_t item = Item_469fc0(self, i, j);
                int32_t x = ((TrunkPanel_SlideX - l) + r) / 2 + l;
                int32_t y = (b - t) / 2 + t;
                CALL(CardTile_SpiralTo, item, x, y, 0x800);
            }
        }
        *(int32_t *)(self + 0x1ac) = *(int32_t *)(self + 0x1ac) + 1;
        return;
    case 2:
        if (AllIdle_469fc0(self)) {
            *(int32_t *)(self + 0x1ac) = *(int32_t *)(self + 0x1ac) + 1;
        }
        return;
    case 3:
        Prelude_469fc0(self);
        for (i = 0; i < 3; i++) {
            int32_t l = GAME_VAR(int32_t, ADDR(DeckTable_RowRects) + i * 0x10);
            int32_t t = GAME_VAR(int32_t, 0x5db664 + i * 0x10);
            int32_t r = GAME_VAR(int32_t, 0x5db668 + i * 0x10);
            int32_t b = GAME_VAR(int32_t, 0x5db66c + i * 0x10);
            for (j = 0; j < Cnt_469fc0(self, i); j++) {
                uint32_t item = Item_469fc0(self, i, j);
                int32_t x = ((TrunkPanel_SlideX - l) + r) / 2 + l;
                int32_t y;
                *(uint32_t *)(item + 0x80) = 0x100;
                *(int32_t *)(item + 0x54) = x;
                y = (b - t) / 2 + t;
                *(int32_t *)(item + 0x58) = y;
                CALL(CardTile_Bounce, Item_469fc0(self, i, j));
            }
        }
        TrunkPanel_ListStale = 1;
        TrunkPanel_ScrollPending = 0;
        DeckTable_PointedTile = (CardTile *)(0);
        DeckTable_ShowPointed = 0;
        *(int32_t *)(self + 0x1ac) = 0;
        return;
    case 10:
        *(int32_t *)(self + 0x1b0) = -1;
        *(int32_t *)(self + 0x1ac) = *(int32_t *)(self + 0x1ac) + 1;
        return;
    case 0xb:
    case 0xe: {
        int32_t done = 0;
        uint32_t n = (uint32_t)Cnt_469fc0(self, 0);
        uint32_t stride = *(uint32_t *)(self + 0x1b4);
        uint32_t u4 = (n + stride - 1) / stride;
        uint32_t v = *(uint32_t *)(self + 0x1b0) + 1;
        *(uint32_t *)(self + 0x1b0) = v;
        if (v & 1) {
            for (i = 0; i < 3; i++) {
                if (state == 0xb) {
                    if (i == 0) {
                        int32_t h = *(int32_t *)(self + 0x1b0) >> 1;
                        for (j = 0; j < (int32_t)u4; j++) {
                            int32_t cnt = Cnt_469fc0(self, 0);
                            int32_t st = *(int32_t *)(self + 0x1b4);
                            int32_t idx = st * j + h;
                            if (idx < cnt && h < st) {
                                uint32_t it = Item_469fc0(self, 0, idx);
                                *(uint16_t *)(it + 0x6e) &= 0x7fff;
                                *(uint32_t *)(it + 0x20) = 0;
                                *(uint32_t *)(it + 0x80) = 0;
                                *(uint8_t *)(it + 0x84) = 1;
                                it = Item_469fc0(self, 0, idx);
                                *(uint32_t *)(it + 0x70) = 0x80;
                            } else {
                                done++;
                            }
                        }
                    } else {
                        int32_t h = *(int32_t *)(self + 0x1b0) >> 1;
                        int32_t cnt = Cnt_469fc0(self, i);
                        if (h < cnt) {
                            uint32_t it = Item_469fc0(self, i, h);
                            *(uint16_t *)(it + 0x6e) &= 0x7fff;
                            *(uint32_t *)(it + 0x20) = 0;
                            *(uint32_t *)(it + 0x80) = 0;
                            *(uint8_t *)(it + 0x84) = 1;
                            it = Item_469fc0(self, i, h);
                            *(uint32_t *)(it + 0x70) = 0x80;
                        } else {
                            done++;
                        }
                    }
                } else {
                    int32_t cnt = Cnt_469fc0(self, i);
                    int32_t m = *(int32_t *)(self + 0x1b4);
                    if (m > cnt) m = cnt;
                    if (i == 0) {
                        int32_t h = *(int32_t *)(self + 0x1b0) >> 1;
                        for (j = 0; j < (int32_t)u4; j++) {
                            int32_t idx = (j * *(int32_t *)(self + 0x1b4) - h) - 1 + m;
                            if (idx < Cnt_469fc0(self, 0) && h < m) {
                                uint32_t it = Item_469fc0(self, 0, idx);
                                *(uint16_t *)(it + 0x6c) &= 0x7fff;
                                *(uint8_t *)(it + 0x6f) |= 0x80;
                                *(uint32_t *)(it + 0x20) = 0;
                                *(uint8_t *)(it + 0x84) = 1;
                                *(uint32_t *)(it + 0x80) = 0x80;
                            } else {
                                done++;
                            }
                        }
                    } else {
                        int32_t h = *(int32_t *)(self + 0x1b0) >> 1;
                        if (h < cnt) {
                            uint32_t it = Item_469fc0(self, i, cnt - h - 1);
                            *(uint16_t *)(it + 0x6c) &= 0x7fff;
                            *(uint8_t *)(it + 0x6f) |= 0x80;
                            *(uint32_t *)(it + 0x20) = 0;
                            *(uint8_t *)(it + 0x84) = 1;
                            *(uint32_t *)(it + 0x80) = 0x80;
                        } else {
                            done++;
                        }
                    }
                }
            }
        }
        if (done == (int32_t)(u4 + 2)) {
            *(int32_t *)(self + 0x1ac) = *(int32_t *)(self + 0x1ac) + 1;
        }
        return;
    }
    case 0xc: {
        int ok = 1;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < Cnt_469fc0(self, i); j++) {
                uint32_t it = Item_469fc0(self, i, j);
                if (*(int32_t *)(it + 0x20) != 4) ok = 0;
            }
        }
        if (ok) {
            int32_t s = *(int32_t *)(self + 0x1ac);
            *(int32_t *)(self + 0x1b0) = -1;
            *(int32_t *)(self + 0x1ac) = s + 1;
        }
        return;
    }
    case 0xd:
        Prelude_469fc0(self);
        TrunkPanel_ListStale = 1;
        TrunkPanel_ScrollPending = 0;
        DeckTable_PointedTile = (CardTile *)(0);
        DeckTable_ShowPointed = 0;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < Cnt_469fc0(self, i); j++) {
                uint32_t it = Item_469fc0(self, i, j);
                *(uint16_t *)(it + 0x6c) &= 0x7fff;
                *(uint8_t *)(it + 0x6f) |= 0x80;
                *(uint32_t *)(it + 0x20) = 0;
                *(uint8_t *)(it + 0x84) = 1;
                *(uint32_t *)(it + 0x80) = 0x80;
                it = Item_469fc0(self, i, j);
                *(uint32_t *)(it + 0x80) = 0x60;
                it = Item_469fc0(self, i, j);
                *(uint32_t *)(it + 0x70) = 0x80;
            }
        }
        *(int32_t *)(self + 0x1ac) = *(int32_t *)(self + 0x1ac) + 1;
        return;
    case 0xf:
        if (AllIdle_469fc0(self)) {
            *(int32_t *)(self + 0x1ac) = 0;
        }
        return;
    default:
        return;
    }
}
