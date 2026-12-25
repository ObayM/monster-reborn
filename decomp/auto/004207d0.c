#include "../decomp.h"

static int32_t Sar32_4207d0(int32_t v, uint32_t n)
{
    uint32_t u = (uint32_t)v;
    n &= 31;
    if (v < 0) {
        return (int32_t)~((~u) >> n);
    }
    return (int32_t)(u >> n);
}

static uint32_t VtblSlot_4207d0(uint32_t obj, uint32_t off)
{
    return *(uint32_t *)(*(uint32_t *)obj + off);
}

static uint32_t StrLen_4207d0(const uint8_t *s)
{
    uint32_t n = 0;
    while (s[n] != 0) {
        n++;
    }
    return n;
}

static int StrDiff_4207d0(const uint8_t *a, const uint8_t *b)
{
    for (;;) {
        uint8_t ca = *a;
        uint8_t cb = *b;
        if (ca != cb) {
            return ca < cb ? -1 : 1;
        }
        if (ca == 0) {
            return 0;
        }
        a++;
        b++;
    }
}

static void CopyBytes_4207d0(uint32_t dst, uint32_t src, uint32_t len)
{
    uint32_t i;
    for (i = 0; i < len; i++) {
        *(uint8_t *)(dst + i) = *(uint8_t *)(src + i);
    }
}

/* advances one tick of the title/loading state machine */
GAME_FN(0x4207d0, THISCALL, void, LanScreen_Update, (uint8_t *self))
{
    uint8_t *g = (uint8_t *)guest_frame();
    uint32_t key6;
    uint32_t hit;
    uint8_t *cfg;

    {
        uint32_t obj = (uint32_t)Mouse_Object;
        CALL_THIS(VtblSlot_4207d0(obj, 4), obj,
                  (uint32_t)(g + 0x1c), (uint32_t)(g + 0x20));
    }

    switch (FIELD(uint32_t, self, 0x9c)) {
    case 0:
        FIELD(uint32_t, self, 0x9c) = 1;
        FIELD(uint32_t, self, 0xa0) = 0;
        FIELD(uint32_t, self, 0xa4) = 0;
        FIELD(uint8_t, self, 0xf0) = 1;
        FIELD(uint32_t, self, 0x104) = FIELD(uint32_t, self, 0xfc);
        CALL(LanScreen_PointAtButton, self, 0);
        break;

    case 1:
        CALL(TextInput_HandleKeys, (uint32_t)(self + 0xdc));

        if (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 1) & 0xff) {
            CALL(LanScreen_PointAtButton, self, 0);
        }
        else if (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 2) & 0xff) {
            CALL(LanScreen_PointAtButton, self, 1);
        }

        {
            uint32_t gobj = (uint32_t)Mouse_Object;
            if (CALL_THIS(VtblSlot_4207d0(gobj, 0x2c), gobj) & 0xff) {
                int32_t cfg24 = FIELD(int32_t, (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x18), 0x24);
                int32_t cfg2c = FIELD(int32_t, (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x18), 0x2c);
                int32_t sum = (int32_t)((uint32_t)cfg24 + (uint32_t)cfg2c);
                int32_t x0 = cfg24 / 1000;
                int32_t x1 = sum / 1000;
                int32_t mx = FIELD(int32_t, g, 0x1c);
                int32_t my = FIELD(int32_t, g, 0x20);
                if (mx >= x0 && mx < x1) {
                    int32_t y0 = cfg24 % 1000;
                    int32_t y1 = sum % 1000;
                    if (my >= y0 && my < y1) {
                        CALL(TextInput_SetCursorAt, (uint32_t)(self + 0xdc), mx);
                    }
                }
            }
        }

        key6 = CALL(Keys_IsPressed, (uint32_t)Keys_Object, 6) & 0xff;
        hit = 0;
        cfg = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x18);

        {
            uint32_t gobj = (uint32_t)Mouse_Object;
            if (CALL_THIS(VtblSlot_4207d0(gobj, 0x2c), gobj) & 0xff) {
                uint32_t got = CALL(ImageList_Get, (uint32_t)(self + 0x10), 6);
                int32_t cfg34;
                int32_t xs;
                int32_t yr;
                int32_t w;
                int32_t h;
                int32_t mx;
                int32_t my;
                CALL_THIS(VtblSlot_4207d0(got, 0x38), got,
                          (uint32_t)(g + 0x18), (uint32_t)(g + 0x14));
                cfg34 = FIELD(int32_t, cfg, 0x34);
                xs = cfg34 / 1000;
                yr = cfg34 % 1000;
                w = FIELD(int32_t, g, 0x18);
                h = FIELD(int32_t, g, 0x14);
                mx = FIELD(int32_t, g, 0x1c);
                my = FIELD(int32_t, g, 0x20);
                if (mx >= xs &&
                    mx < (int32_t)((uint32_t)xs + (uint32_t)w) &&
                    my >= yr &&
                    my < (int32_t)((uint32_t)yr + (uint32_t)h)) {
                    hit = 1;
                }
                else if (key6 != 0) {
                    hit = 1;
                }
            }
            else if (key6 != 0) {
                hit = 1;
            }
        }

        if (hit && FIELD(uint32_t, self, 0xfc) != 0) {
            uint32_t src = FIELD(uint32_t, self, 0xf8);
            uint32_t len;
            if (src == 0) {
                src = ADDR(String_Empty);
            }
            len = StrLen_4207d0((const uint8_t *)(uint32_t)src);
            CALL(String_AssignN, (uint32_t)(self + 0xa8), src, len);
            FIELD(uint8_t, self, 0xf0) = 0;
            FIELD(uint32_t, self, 0x9c) = 2;
            FIELD(uint32_t, self, 0xa0) = 0;
            FIELD(uint32_t, self, 0xa4) = 0;
            CALL(Sound_Play, 0x10000001, 0);
        }

        {
            uint32_t gobj = (uint32_t)Mouse_Object;
            if ((CALL_THIS(VtblSlot_4207d0(gobj, 0x28), gobj) & 0xff) ||
                (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 0x14) & 0xff)) {
                FIELD(uint32_t, self, 0xd8) = 2;
                CALL(Sound_Play, 0x10000002, 0);
            }
        }
        break;

    case 2: {
        uint8_t *scfg = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x18);
        int32_t cnt = FIELD(int32_t, self, 0xa4);
        uint32_t idx = (((uint32_t)cnt) << 3) & 0x1ff;
        int32_t tab = Math_Cosines[idx];
        int32_t cfgC = FIELD(int32_t, scfg, 0x0c);
        int32_t cfg3c = FIELD(int32_t, scfg, 0x3c);
        int32_t negA = (int32_t)(0u - (uint32_t)cfg3c);
        int32_t negC = (int32_t)(0u - (uint32_t)cfgC);
        int32_t remA = negA % 1000;
        int32_t remC = cfgC % 1000;
        int32_t sumrem = (int32_t)((uint32_t)remA + (uint32_t)remC);
        int32_t factor = (int32_t)(0x10000u - (uint32_t)tab);
        int32_t prod = (int32_t)((uint32_t)factor * (uint32_t)sumrem);
        int32_t shifted = Sar32_4207d0(prod, 17);
        int32_t remNegC = negC % 1000;
        uint32_t newcnt;

        FIELD(uint32_t, self, 0xcc) =
            (int32_t)((uint32_t)shifted + (uint32_t)remNegC);

        newcnt = (uint32_t)(cnt + 1);
        FIELD(uint32_t, self, 0xa4) = newcnt;
        if ((int32_t)newcnt > 31) {
            FIELD(uint32_t, self, 0x9c) = 3;
            FIELD(uint32_t, self, 0xa0) = 0;
            FIELD(uint32_t, self, 0xa4) = 0;
        }
        break;
    }

    case 3: {
        uint32_t i;
        uint8_t *scfg;

        if (FIELD(uint32_t, self, 0xa4) == 0) {
            FIELD(uint32_t, self, 0xa4) = 1;
            if (CALL(NetPeer_Initialize, (uint32_t)Net_Object) != 0) {
                uint32_t th1 = CALL(ThreadTable_GetApp);
                uint32_t hwnd;
                uint32_t th2;
                CALL(Window_HideCursor, th1 + 0x14, 0);
                hwnd = CALL(WinApp_GetCurrentWindow);
                WIN32(MessageBoxA, hwnd, STR(0x5eb99c, "Please Install DirectX9"), STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"), 0);
                th2 = CALL(ThreadTable_GetApp);
                CALL(Window_HideCursor, th2 + 0x14, 1);
                FIELD(uint32_t, self, 0xd8) = 2;
                return;
            }
            CALL(LanScreen_PointAtButton, self, 2);
        }

        if (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 3) & 0xff) {
            CALL(LanScreen_PointAtButton, self, 2);
            CALL(Sound_Play, 0x10000000, 0);
        }
        else if (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 4) & 0xff) {
            CALL(LanScreen_PointAtButton, self, 3);
            CALL(Sound_Play, 0x10000000, 0);
        }

        FIELD(uint32_t, self, 0xd4) = 0xffffffff;
        scfg = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x18);
        FIELD(uint32_t, g, 0x10) = 0x48;
        i = 0;

        do {
            uint32_t got = CALL(ImageList_Get, (uint32_t)(self + 0x10), i + 9);
            int32_t fieldval;
            int32_t cfg3c;
            int32_t startx;
            int32_t ystart;
            int32_t w;
            int32_t h;
            int32_t mx;
            int32_t my;

            CALL_THIS(VtblSlot_4207d0(got, 0x38), got,
                      (uint32_t)(g + 0x18), (uint32_t)(g + 0x14));

            fieldval = FIELD(int32_t, scfg, FIELD(uint32_t, g, 0x10) + 4);
            cfg3c = FIELD(int32_t, scfg, 0x3c);
            startx = (int32_t)((uint32_t)(fieldval / 1000) + (uint32_t)(cfg3c / 1000));
            ystart = (int32_t)((uint32_t)(fieldval % 1000) + FIELD(uint32_t, self, 0xcc));
            w = FIELD(int32_t, g, 0x18);
            h = FIELD(int32_t, g, 0x14);
            mx = FIELD(int32_t, g, 0x1c);
            my = FIELD(int32_t, g, 0x20);

            if (mx >= startx &&
                mx < (int32_t)((uint32_t)startx + (uint32_t)w) &&
                my >= ystart &&
                my < (int32_t)((uint32_t)ystart + (uint32_t)h)) {
                uint32_t gobj;
                FIELD(uint32_t, self, 0xd4) = (i == 0) ? 1u : 0u;
                gobj = (uint32_t)Mouse_Object;
                if ((CALL_THIS(VtblSlot_4207d0(gobj, 0x2c), gobj) & 0xff) ||
                    (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 6) & 0xff)) {
                    FIELD(uint32_t, self, 0x9c) = 4;
                    FIELD(uint32_t, self, 0xa0) = 0;
                    FIELD(uint32_t, self, 0xa4) = 0;
                    CALL(Sound_Play, 0x10000001, 0);
                }
            }

            i++;
            FIELD(uint32_t, g, 0x10) = FIELD(uint32_t, g, 0x10) + 8;
        } while ((int32_t)FIELD(uint32_t, g, 0x10) < 0x58);

        {
            uint32_t gobj = (uint32_t)Mouse_Object;
            if ((CALL_THIS(VtblSlot_4207d0(gobj, 0x28), gobj) & 0xff) ||
                (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 0x14) & 0xff)) {
                FIELD(uint32_t, self, 0xd8) = 2;
                CALL(Sound_Play, 0x10000002, 0);
            }
        }
        break;
    }

    case 4: {
        uint8_t *scfg = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x18);
        int32_t a = FIELD(int32_t, scfg, 0x3c) % 1000;
        int32_t b = FIELD(int32_t, scfg, 0x5c) % 1000;
        int32_t counter = (int32_t)FIELD(uint32_t, self, 0xa4);
        int32_t sign = (int32_t)FIELD(uint32_t, self, 0xa0);
        int32_t x = a;
        int32_t y = b;
        uint32_t idx;
        int32_t tab;
        int32_t factor;
        int32_t diff;
        int32_t prod;
        int32_t shifted;
        uint32_t newcnt;

        if (sign < 0) {
            x = b;
            y = a;
        }

        idx = (((uint32_t)counter) << 3) & 0x1ff;
        tab = Math_Cosines[idx];
        factor = (int32_t)(0x10000u - (uint32_t)tab);
        diff = (int32_t)((uint32_t)x - (uint32_t)y);
        prod = (int32_t)((uint32_t)factor * (uint32_t)diff);
        shifted = Sar32_4207d0(prod, 17);

        FIELD(uint32_t, self, 0xcc) =
            (int32_t)((uint32_t)shifted - (uint32_t)x);

        newcnt = (uint32_t)(counter + 1);
        FIELD(uint32_t, self, 0xa4) = newcnt;
        if ((int32_t)newcnt > 31) {
            FIELD(uint32_t, self, 0xa0) = 0;
            FIELD(uint32_t, self, 0xa4) = 0;
            FIELD(uint32_t, self, 0x9c) = (sign >= 0) ? 5u : 3u;
        }
        break;
    }

    case 5: {
        uint32_t ret;
        if (FIELD(uint32_t, self, 0xd4) == 0) {
            uint32_t ptr = FIELD(uint32_t, self, 0xc0);
            if (ptr == 0) {
                ptr = ADDR(String_Empty);
            }
            ret = CALL(NetPeer_FindHosts, (uint32_t)Net_Object,
                            ptr, FIELD(uint32_t, self, 0xb8));
            if (ret == 0) {
                FIELD(uint32_t, self, 0x9c) = 6;
                FIELD(uint32_t, self, 0xa0) = 0;
                FIELD(uint32_t, self, 0xa4) = 0;
                return;
            }
        }
        else {
            uint32_t ptr = FIELD(uint32_t, self, 0xac);
            if (ptr == 0) {
                ptr = ADDR(String_Empty);
            }
            ret = CALL(NetPeer_Host, (uint32_t)Net_Object,
                            ptr, FIELD(uint32_t, self, 0xb8));
            if (ret == 0) {
                FIELD(uint32_t, self, 0x9c) = 7;
                FIELD(uint32_t, self, 0xa0) = 0;
                FIELD(uint32_t, self, 0xa4) = 0;
                return;
            }
        }

        FIELD(uint32_t, self, 0x9c) = 4;
        FIELD(uint32_t, self, 0xa0) = 0xffffffff;
        FIELD(uint32_t, self, 0xa4) = 0;
        return;
    }

    case 6: {
        uint32_t head;
        uint32_t cur;

        if (FIELD(uint32_t, self, 0xa4) == 0) {
            CALL(LanScreen_PointAtButton, self, 4);
            FIELD(uint32_t, self, 0xa4) = FIELD(uint32_t, self, 0xa4) + 1;
        }

        head = CALL(NetPeer_LockHostList, (uint32_t)Net_Object);
        FIELD(uint32_t, g, 0x14) = head;

        if (head != 0) {
            cur = FIELD(uint32_t, head, 0x18);
            if (cur != head) {
                FIELD(uint32_t, g, 0x2c) = 0;
                FIELD(uint32_t, g, 0x18) = cur;
                FIELD(uint32_t, g, 0x28) = 0;

                do {
                    uint32_t begin = FIELD(uint32_t, self, 0xbfc);
                    int32_t count_s = (begin == 0)
                        ? 0
                        : Sar32_4207d0((int32_t)(FIELD(uint32_t, self, 0xc00) - begin), 4);
                    uint32_t count = (uint32_t)count_s;

                    if ((int32_t)FIELD(uint32_t, g, 0x2c) == (int32_t)count) {
                        uint32_t obj;
                        CALL(SharedRef_InitLanGame, (uint32_t)(g + 0x48), 0, 0);
                        obj = CALL(Mem_Alloc, 0xf0);
                        FIELD(uint32_t, g, 0x10) = obj;
                        if (obj != 0) {
                            *(uint32_t *)obj = 0;
                            CALL(Vector_ConstructWithAlloc, obj + 4, (uint32_t)(g + 0x27));
                            CALL(TextSprite_Init, obj + 0x14);
                        }
                        else {
                            obj = 0;
                        }
                        CALL(SharedRef_Set, (uint32_t)(g + 0x48), obj);
                        CALL(Vector_InsertLanGame, (uint32_t)(self + 0xbf8),
                                  FIELD(uint32_t, self, 0xc00), (uint32_t)(g + 0x48));
                        CALL(SharedRef_DestructLanGame, (uint32_t)(g + 0x48));
                    }

                    begin = FIELD(uint32_t, self, 0xbfc);
                    {
                        uint32_t entry = *(uint32_t *)(begin + FIELD(uint32_t, g, 0x28) + 4);
                        uint32_t nodeval;
                        FIELD(uint32_t, g, 0x10) = entry;

                        nodeval = (FIELD(uint32_t, cur, 0x10) != 0)
                            ? FIELD(uint32_t, cur, 0x14)
                            : 0;
                        *(uint32_t *)entry = nodeval;

                        if (FIELD(uint32_t, cur, 0x10) != 0) {
                            uint32_t obj2 = *(uint32_t *)cur;
                            uint32_t srcstr = FIELD(uint32_t, (uint8_t *)(uint32_t)obj2, 0x30);
                            uint32_t existing;
                            uint32_t j;
                            uint8_t *strbuf = g + 0x58;
                            strbuf[0] = String_Blank;
                            for (j = 1; j < 0x104; j++) {
                                strbuf[j] = 0;
                            }
                            if (srcstr != 0) {
                                CALL(String_WideToAnsiChecked, (uint32_t)strbuf, srcstr, 0x104);
                            }
                            existing = *(uint32_t *)(entry + 8);
                            if (existing == 0) {
                                existing = ADDR(String_Empty);
                            }
                            if (StrDiff_4207d0((const uint8_t *)(uint32_t)existing, strbuf) != 0) {
                                uint32_t len = StrLen_4207d0(strbuf);
                                if (CALL(String_Reserve, entry + 4, len, 1) & 0xff) {
                                    uint32_t dst = *(uint32_t *)(entry + 8);
                                    CopyBytes_4207d0(dst, (uint32_t)strbuf, len);
                                    CALL(String_SetLength, entry + 4, len);
                                }
                                {
                                    uint32_t idx = CALL(Language_AdjustId, 1);
                                    CALL(Font_SetFaceByIndex, entry + 0x94, idx);
                                    CALL(Font_SetColor, entry + 0x94, 0xff);
                                    CALL(Font_SetShadowColor, entry + 0x94, 0xffffffff);
                                    CALL(Font_SetWeight, entry + 0x94, 700);
                                    CALL(Font_SetHeight, entry + 0x94, 0x12);
                                    CALL(String_Assign, entry + 0x94, entry + 4);
                                    CALL(TextSprite_Draw, entry + 0x14);
                                }
                            }
                        }
                    }

                    cur = FIELD(uint32_t, cur, 0x18);
                    FIELD(uint32_t, g, 0x2c) = FIELD(uint32_t, g, 0x2c) + 1;
                    FIELD(uint32_t, g, 0x28) = FIELD(uint32_t, g, 0x28) + 0x10;
                    FIELD(uint32_t, g, 0x18) = cur;
                } while (cur != head);
            }
        }

        CALL(NetPeer_UnlockHostList, (uint32_t)Net_Object);

        {
            uint32_t gobj = (uint32_t)Mouse_Object;
            if ((CALL_THIS(VtblSlot_4207d0(gobj, 0x28), gobj) & 0xff) ||
                (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 0x14) & 0xff)) {
                CALL(NetPeer_StopSearch, (uint32_t)Net_Object);
                CALL(NetPeer_Close, (uint32_t)Net_Object);
                FIELD(uint32_t, self, 0x9c) = 4;
                FIELD(uint32_t, self, 0xa0) = 0xffffffff;
                FIELD(uint32_t, self, 0xa4) = 0;
                CALL(Sound_Play, 0x10000002, 0);
                return;
            }
        }

        FIELD(uint32_t, self, 0xd0) = 0xffffffff;
        FIELD(uint32_t, g, 0x10) = 0x0e;
        {
            uint32_t emb = (uint32_t)(self + 0x10);
            uint32_t p = FIELD(uint32_t, self, 0x60);
            uint32_t idx;
            uint32_t arr;
            uint32_t arr2;
            uint32_t elem;
            CALL_THIS(VtblSlot_4207d0(p, 0), p, (uint32_t)(g + 0x10));
            idx = FIELD(uint32_t, g, 0x10);
            CALL_THIS(VtblSlot_4207d0(emb, 8), emb, idx, 0xffffffff);

            arr = FIELD(uint32_t, self, 0x38);
            *(uint32_t *)(arr + idx * 4) = 0;

            arr2 = FIELD(uint32_t, self, 0x70);
            elem = *(uint32_t *)(arr2 + idx * 8 + 4);
            CALL_THIS(VtblSlot_4207d0(elem, 0x38), elem,
                      (uint32_t)(g + 0x40), (uint32_t)(g + 0x44));
        }

        {
            uint8_t *scfg = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x18);
            int32_t c74 = FIELD(int32_t, scfg, 0x74);
            int32_t c0c = FIELD(int32_t, scfg, 0x0c);
            int32_t startx = (int32_t)((uint32_t)(c74 / 1000) + (uint32_t)(c0c / 1000));
            int32_t mx = FIELD(int32_t, g, 0x1c);
            int32_t width = FIELD(int32_t, g, 0x40);

            if (mx >= startx &&
                mx < (int32_t)((uint32_t)startx + (uint32_t)width)) {
                int32_t y = c74 % 1000;
                uint32_t idx = 0;
                uint32_t off = 0;
                int32_t h = FIELD(int32_t, g, 0x44);
                int32_t my = FIELD(int32_t, g, 0x20);

                for (;;) {
                    uint32_t begin = FIELD(uint32_t, self, 0xbfc);
                    uint32_t total;
                    uint32_t entry;
                    if (begin == 0) {
                        break;
                    }
                    total = (uint32_t)Sar32_4207d0(
                        (int32_t)(FIELD(uint32_t, self, 0xc00) - begin), 4);
                    if (idx >= total) {
                        break;
                    }
                    entry = *(uint32_t *)(begin + off + 4);
                    if (*(uint32_t *)entry != 0 &&
                        my >= y &&
                        my < (int32_t)((uint32_t)y + (uint32_t)h)) {
                        FIELD(uint32_t, self, 0xd0) = idx;
                        break;
                    }
                    idx++;
                    off += 0x10;
                    y = (int32_t)((uint32_t)y + (uint32_t)h);
                }
            }
        }

        {
            int32_t d0 = (int32_t)FIELD(uint32_t, self, 0xd0);
            uint32_t begin = FIELD(uint32_t, self, 0xbfc);
            uint32_t total = (begin == 0)
                ? 0
                : (uint32_t)Sar32_4207d0(
                    (int32_t)(FIELD(uint32_t, self, 0xc00) - begin), 4);

            if (((uint32_t)(d0 + 1) < total) &&
                (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 2) & 0xff)) {
                CALL(LanScreen_PointAtButton, self, d0 + 5);
                CALL(Sound_Play, 0x10000000, 0);
            }
            else if ((d0 - 1) >= 0 &&
                     (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 1) & 0xff)) {
                CALL(LanScreen_PointAtButton, self, d0 + 3);
                CALL(Sound_Play, 0x10000000, 0);
            }

            if (d0 >= 0) {
                uint32_t gobj = (uint32_t)Mouse_Object;
                if ((CALL_THIS(VtblSlot_4207d0(gobj, 0x2c), gobj) & 0xff) ||
                    (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 6) & 0xff)) {
                    uint32_t ptr = FIELD(uint32_t, self, 0xac);
                    uint32_t eptr;
                    uint32_t val;
                    uint32_t ret;
                    if (ptr == 0) {
                        ptr = ADDR(String_Empty);
                    }
                    begin = FIELD(uint32_t, self, 0xbfc);
                    eptr = *(uint32_t *)(begin + ((uint32_t)d0 << 4) + 4);
                    val = *(uint32_t *)eptr;
                    ret = CALL(NetPeer_Join, (uint32_t)Net_Object, ptr, val);
                    if (ret == 0) {
                        FIELD(uint32_t, self, 0x9c) = 7;
                        FIELD(uint32_t, self, 0xa0) = 0;
                        FIELD(uint32_t, self, 0xa4) = 0;
                        CALL(Sound_Play, 0x10000001, 0);
                    }
                }
            }
        }
        break;
    }

    case 7: {
        switch (FIELD(uint32_t, self, 0xa4)) {
        case 0:
            CALL(Net_Reset);
            FIELD(uint32_t, self, 0xa4) = FIELD(uint32_t, self, 0xa4) + 1;
            break;

        case 1: {
            uint32_t gobj = (uint32_t)Mouse_Object;
            if ((CALL_THIS(VtblSlot_4207d0(gobj, 0x28), gobj) & 0xff) ||
                (CALL(Keys_IsPressed, (uint32_t)Keys_Object, 0x14) & 0xff)) {
                CALL(NetPeer_Close, (uint32_t)Net_Object);
                FIELD(uint32_t, self, 0x9c) = 4;
                FIELD(uint32_t, self, 0xa0) = 0xffffffff;
                FIELD(uint32_t, self, 0xa4) = 0;
                CALL(Sound_Play, 0x10000002, 0);
                return;
            }
            if (CALL(NetPeer_HasBothPlayers) != 0) {
                FIELD(uint32_t, self, 0xa4) = FIELD(uint32_t, self, 0xa4) + 1;
            }
            return;
        }

        case 2: {
            uint32_t len_orig = FIELD(uint32_t, self, 0xb0);
            uint32_t maxlen = String_NoPosition;
            uint32_t ebx = len_orig;
            if (maxlen < ebx) {
                ebx = maxlen;
            }

            if ((uint32_t)(self + 0xa8) == ADDR(Lan_MyName)) {
                uint32_t cur;
                uint32_t rem;
                uint32_t move;
                if (Lan_MyNameLength < ebx) {
                    CALL(String_ThrowOutOfRange);
                }
                CALL(Str_Unshare, (uint32_t)ADDR(Lan_MyName));
                cur = Lan_MyNameLength;
                rem = (uint32_t)(cur - ebx);
                move = maxlen;
                if (rem < move) {
                    move = rem;
                }
                if (move != 0) {
                    uint32_t data = Lan_MyNameText;
                    uint32_t dst = (uint32_t)(data + ebx);
                    uint32_t src = (uint32_t)(dst + move);
                    uint32_t count = (uint32_t)(rem - move);
                    uint32_t newlen;
                    CALL(Mem_MoveBytes, dst, src, count);
                    newlen = Lan_MyNameLength - move;
                    if (CALL(String_Reserve, (uint32_t)ADDR(Lan_MyName), newlen, 0) & 0xff) {
                        CALL(String_SetLength, (uint32_t)ADDR(Lan_MyName), newlen);
                    }
                }
                CALL(String_Erase, (uint32_t)ADDR(Lan_MyName), 0, 0);
            }
            else {
                int optimized = 0;
                uint32_t srcptr = 0;
                if (ebx != 0 && ebx == len_orig) {
                    srcptr = FIELD(uint32_t, self, 0xac);
                    if (srcptr == 0) {
                        srcptr = ADDR(String_Empty);
                    }
                    if (*(uint8_t *)(srcptr - 1) < 0xfe) {
                        optimized = 1;
                    }
                }

                if (optimized) {
                    uint32_t ptr;
                    CALL(String_Tidy, (uint32_t)ADDR(Lan_MyName), 1);
                    ptr = FIELD(uint32_t, self, 0xac);
                    if (ptr == 0) {
                        ptr = ADDR(String_Empty);
                    }
                    Lan_MyNameText = ptr;
                    Lan_MyNameLength = FIELD(uint32_t, self, 0xb0);
                    GAME_VAR(uint32_t, 0x5f326c) = FIELD(uint32_t, self, 0xb4);
                    *(uint8_t *)(ptr - 1) = (uint8_t)(*(uint8_t *)(ptr - 1) + 1);
                }
                else {
                    if (CALL(String_Reserve, (uint32_t)ADDR(Lan_MyName), ebx, 1) & 0xff) {
                        uint32_t src = FIELD(uint32_t, self, 0xac);
                        uint32_t dst = Lan_MyNameText;
                        if (src == 0) {
                            src = ADDR(String_Empty);
                        }
                        CopyBytes_4207d0(dst, src, ebx);
                        Lan_MyNameLength = ebx;
                        *(uint8_t *)(Lan_MyNameText + ebx) = 0;
                    }
                }
            }

            CALL(NetPeer_GetPlayerName, (uint32_t)Net_Object,
                      (uint32_t)(g + 0x30), 1);

            {
                uint32_t len2 = FIELD(uint32_t, g, 0x38);
                uint32_t max2 = String_NoPosition;
                uint32_t ebx2 = len2;
                int optimized2 = 0;
                uint32_t srcptr = 0;
                if (max2 < ebx2) {
                    ebx2 = max2;
                }
                if (ebx2 != 0 && ebx2 == len2) {
                    srcptr = FIELD(uint32_t, g, 0x34);
                    if (srcptr == 0) {
                        srcptr = ADDR(String_Empty);
                    }
                    if (*(uint8_t *)(srcptr - 1) < 0xfe) {
                        optimized2 = 1;
                    }
                }

                if (optimized2) {
                    uint32_t ptr;
                    CALL(String_Tidy, (uint32_t)ADDR(Lan_TheirName), 1);
                    ptr = FIELD(uint32_t, g, 0x34);
                    if (ptr == 0) {
                        ptr = ADDR(String_Empty);
                    }
                    Lan_TheirNameText = ptr;
                    Lan_TheirNameLength = FIELD(uint32_t, g, 0x38);
                    GAME_VAR(uint32_t, 0x5f327c) = FIELD(uint32_t, g, 0x3c);
                    *(uint8_t *)(ptr - 1) = (uint8_t)(*(uint8_t *)(ptr - 1) + 1);
                }
                else {
                    if (CALL(String_Reserve, (uint32_t)ADDR(Lan_TheirName), ebx2, 1) & 0xff) {
                        uint32_t src = FIELD(uint32_t, g, 0x34);
                        uint32_t dst = Lan_TheirNameText;
                        if (src == 0) {
                            src = ADDR(String_Empty);
                        }
                        CopyBytes_4207d0(dst, src, ebx2);
                        Lan_TheirNameLength = ebx2;
                        *(uint8_t *)(Lan_TheirNameText + ebx2) = 0;
                    }
                }
            }

            {
                uint32_t p = FIELD(uint32_t, g, 0x34);
                if (p != 0) {
                    uint8_t ref = *(uint8_t *)(p - 1);
                    if (ref == 0 || ref == 0xff) {
                        CALL(Mem_Free, p - 1);
                    }
                    else {
                        *(uint8_t *)(p - 1) = (uint8_t)(ref - 1);
                    }
                }
            }
            FIELD(uint32_t, g, 0x34) = 0;
            FIELD(uint32_t, g, 0x38) = 0;
            FIELD(uint32_t, g, 0x3c) = 0;
            CALL(Duel_SetUp, 3, 0);
            FIELD(uint32_t, self, 0xa4) = FIELD(uint32_t, self, 0xa4) + 1;
            break;
        }

        case 3:
            if (CALL(Net_ExchangeDecks) != 0) {
                FIELD(uint32_t, self, 0xa4) = FIELD(uint32_t, self, 0xa4) + 1;
            }
            if (CALL(Net_IsLost) != 0) {
                CALL(NetPeer_Close, (uint32_t)Net_Object);
                FIELD(uint32_t, self, 0x9c) = 8;
                FIELD(uint32_t, self, 0xa0) = 0;
                FIELD(uint32_t, self, 0xa4) = 0;
            }
            break;

        case 4:
            FIELD(uint32_t, self, 0xd8) = 7;
            break;
        }
        break;
    }

    case 8:
        CALL(NetPeer_Close, (uint32_t)Net_Object);
        FIELD(uint32_t, self, 0xd8) = 4;
        break;
    }
}
