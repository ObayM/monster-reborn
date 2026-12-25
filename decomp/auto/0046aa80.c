#include "../decomp.h"

/* per-frame drag/hover handler: clamps the cursor, flags the objects it overlaps, advances the state machine */
GAME_FN(0x46aa80, THISCALL, uint32_t, SelectBox_Update, (uint8_t *self)) {
    int32_t x = 0, y = 0;
    uint32_t vec[4];
    uint8_t flag;

    flag = (uint8_t)CALL(Keys_IsHeld, (uint32_t)Keys_Object, 0x16);
    {
        uint32_t *obj = (uint32_t *)(uint32_t)Mouse_Object;
        CALL_THIS(((uint32_t *)*obj)[1], obj, &x, &y);
    }

    if (FIELD(uint8_t, self, 8) != 0) {
        int32_t R = TrunkPanel_SlideX + 0x2a7;
        int32_t L = GAME_VAR(int32_t, ADDR(DeckTable_RowRects)) - 0x2d;
        int32_t m = (x < R) ? x : R;
        if (L > m) {
            x = L;
        } else if (x >= R) {
            x = R;
        }
        if (y < 599) {
            if (y < 0) y = 0;
        } else {
            y = 599;
        }
        CALL(DashRect_SetRect, self + 4, FIELD(uint32_t, self, 0x150), FIELD(uint32_t, self, 0x154), x, y, 9999);

        {
            uint32_t base = (uint32_t)DeckTable_Current;
            int32_t mode = FIELD(int32_t, base, 0xbdc);
            int32_t w = 0, h = 0;
            int32_t n;
            int32_t idx, counter;
            int32_t halfW, halfH;
            uint32_t sizeObj, ptr, begin, end;
            uint32_t *sp;

            sizeObj = CALL(ImageList_Get, (uint32_t)CardArt_MiniList, 0);
            sp = (uint32_t *)*(uint32_t *)sizeObj;
            CALL_THIS(sp[0x38 / 4], sizeObj, &w, &h);
            idx = 0;
            halfW = w / 2;
            halfH = h / 2;

            if (mode == 0) {
                n = FIELD(int32_t, self, 0x158);
            } else {
                uint32_t p = (uint32_t)(mode + 2) * 16 + base;
                uint32_t b = FIELD(uint32_t, p, 4);
                if (b == 0) n = 0;
                else n = ((int32_t)(FIELD(uint32_t, p, 8) - b)) >> 4;
            }
            ptr = (uint32_t)(mode + 2) * 16 + base;
            CALL(Vector_ConstructTileCopy, vec, ptr);

            begin = vec[1];
            end = vec[2];
            counter = 0;
            if (begin != end) {
                uint32_t ecx = begin + 4;
                do {
                    uint32_t obj = FIELD(uint32_t, ecx, 0);
                    int32_t px = FIELD(int32_t, obj, 0x54);
                    int32_t py = FIELD(int32_t, obj, 0x58);
                    int32_t cnt, dx;
                    int reset = 0;

                    if (begin == 0) cnt = 0;
                    else cnt = ((int32_t)(end - begin)) >> 4;

                    if (idx == cnt - 1) {
                        reset = 1;
                    } else if (mode != 3) {
                        counter++;
                        if (counter == n) reset = 1;
                    }
                    if (reset) {
                        counter = 0;
                        dx = halfW * 2;
                    } else {
                        dx = FIELD(int32_t, FIELD(uint32_t, ecx, 0x10), 0x54) - px;
                    }

                    if (flag == 0) {
                        FIELD(uint32_t, obj, 0x44) = 0;
                    }

                    if (px - halfW <= FIELD(int32_t, self, 0x140) &&
                        dx - halfW + px > FIELD(int32_t, self, 0x138) &&
                        py - halfH <= FIELD(int32_t, self, 0x144) &&
                        halfH + py > FIELD(int32_t, self, 0x13c) &&
                        FIELD(int32_t, (uint32_t)DeckTable_Current, 0xbdc) == mode) {
                        FIELD(uint32_t, FIELD(uint32_t, ecx, 0), 0x44) = 1;
                    }
                    idx++;
                    ecx += 0x10;
                } while (ecx - 4 != end);
            }

            {
                uint32_t it = begin;
                while (it != end) {
                    CALL_THIS(*(uint32_t *)*(uint32_t *)it, it, 0);
                    it += 0x10;
                }
            }
            CALL(Mem_Free, vec[1]);
        }
    }

    {
        uint32_t st = FIELD(uint32_t, self, 0);
        if (st == 1) {
            int32_t L = GAME_VAR(int32_t, ADDR(DeckTable_RowRects)) - 0x2d;
            if (x > L && x < TrunkPanel_SlideX + 0x2a7) {
                FIELD(uint8_t, self, 8) = 1;
                FIELD(int32_t, self, 0x154) = y;
                FIELD(int32_t, self, 0x150) = x;
                CALL(DashRect_SetRect, self + 4, x, y, x, y, 9999);
                FIELD(uint32_t, self, 0) = 2;
                FIELD(uint32_t, (uint32_t)DeckTable_Current, 0x1bc) = 1;
                return 0;
            }
            FIELD(uint32_t, self, 0) = 0;
        } else if (st == 3) {
            uint32_t r;
            FIELD(uint8_t, self, 8) = 0;
            r = CALL(DeckTable_CountPicked, (uint32_t)DeckTable_Current);
            FIELD(uint32_t, self, 0) = (r != 0) ? 4 : 0;
            FIELD(uint32_t, (uint32_t)DeckTable_Current, 0x1bc) = 10;
            return 0;
        }
    }
    return 0;
}
