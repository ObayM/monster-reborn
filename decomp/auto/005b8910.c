#include "../decomp.h"

#define G_A4 GAME_VAR(uint32_t, Menu_State)

GAME_FN(0x5b8910, CDECLCALL, uint32_t, Menu_Step, (void)) {
    uint16_t mask = GAME_VAR(uint16_t, Menu_Actions);
    uint32_t state;
    int esi;
    uint32_t *tbl = (uint32_t *)Menu_ActionOrder;

    if (mask == 0) {
        GAME_VAR(uint16_t, Menu_State) &= 0xfffe;
        GAME_VAR(uint16_t, Menu_Cursor) &= 0xff00;
        CALL(Pointer_HideAction);
        return 0;
    }
    state = GAME_VAR(uint32_t, Menu_Cursor) & 0xff;
    if (state == 0) {
        uint32_t v;
        GAME_VAR(uint16_t, 0xa55040) &= 0xfffe;
        v = G_A4;
        GAME_VAR(uint16_t, Menu_State) = (uint16_t)((((uint8_t)tbl[0] & 0xf) << 3) | (v & 0xff87));
        esi = 0;
        {
            uint32_t *p = tbl;
            int found = 0;
            do {
                if (((uint32_t)mask & (1u << (*p & 31))) != 0) { found = 1; break; }
                p++;
                esi++;
            } while ((uint32_t)p < 0x5dd9b4);
            if (found) {
                uint32_t c = G_A4;
                GAME_VAR(uint16_t, Menu_State) = (uint16_t)((((uint8_t)tbl[esi] & 0xf) << 3) | (c & 0xff87));
            }
        }
        CALL(Cursor_Remember);
        if ((GAME_VAR(uint8_t, Menu_State) & 0x78) == 0x60) {
            CALL(Pointer_HideAction);
        } else {
            CALL(Pointer_ShowAction, (G_A4 >> 3) & 0xf);
        }
        {
            uint32_t c = GAME_VAR(uint32_t, Menu_Cursor);
            uint8_t b = GAME_VAR(uint8_t, Menu_Cursor);
            c = (c + 1) ^ b;
            GAME_VAR(uint16_t, Menu_Cursor) ^= (uint16_t)(c & 0xff);
        }
        return 0;
    }
    if (state != 1) {
        GAME_VAR(uint16_t, Menu_State) &= 0xfffe;
        GAME_VAR(uint16_t, Menu_Cursor) &= 0xff00;
        return 0;
    }
    {
        uint16_t r = (uint16_t)CALL(Cursor_GetCard);
        uint32_t f = GAME_VAR(uint32_t, Input_Pressed);
        if (r != 0 && (f & 0x100)) {
            f = (f & 0xfffffeff) | 0x400;
            GAME_VAR(uint32_t, Input_Pressed) = f;
        }
        if (f & 0x400) {
            uint32_t ebx = G_A4;
            uint32_t cur = (ebx >> 3) & 0xf;
            uint32_t *p = tbl;
            esi = 0;
            do {
                if (cur == *p) break;
                p++;
                esi++;
            } while ((uint32_t)p < 0x5dd9b4);
            esi++;
            if (esi < 0x1a) {
                do {
                    uint32_t m = GAME_VAR(uint16_t, Menu_Actions);
                    int idx = esi % 13;
                    if (m & (1u << (tbl[idx] & 31))) {
                        GAME_VAR(uint16_t, Menu_State) = (uint16_t)((((uint8_t)tbl[esi % 13] & 0xf) << 3) | (ebx & 0xff87));
                        ebx = G_A4;
                        break;
                    }
                    esi++;
                } while (esi < 0x1a);
            }
            if ((GAME_VAR(uint8_t, Menu_State) & 0x78) == 0x60) {
                CALL(Pointer_HideAction);
            } else {
                CALL(Pointer_ShowAction, (ebx >> 3) & 0xf);
            }
            CALL(Sound_PlayMenu, 0);
        }
    }
    if (CALL(Pick_IsConfirmed) == 0) return 0;
    {
        uint16_t r2;
        uint32_t a, b, c;
        uint32_t *p1, *p2;
        uint32_t t, u;
        uint8_t bl, cl, dl;
        uint16_t ax;

        GAME_VAR(uint8_t, Menu_State) |= 2;
        GAME_VAR(uint16_t, Menu_Cursor) &= 0xff;
        r2 = (uint16_t)CALL(Cursor_GetCard);
        c = GAME_VAR(uint32_t, Cursor_Index);
        b = GAME_VAR(uint32_t, Cursor_Place);
        GAME_VAR(uint16_t, Menu_Card) = r2;
        a = GAME_VAR(uint32_t, Cursor_Player);
        p1 = (uint32_t *)CALL(Card_At, a, b, c);
        c = GAME_VAR(uint32_t, Cursor_Index);
        b = GAME_VAR(uint32_t, Cursor_Place);
        a = GAME_VAR(uint32_t, Cursor_Player);
        p2 = (uint32_t *)CALL(Card_At, a, b, c);
        t = (*p1 >> 24) & 0x7f;
        u = (*p2 >> 12) & 1;
        bl = GAME_VAR(uint8_t, Menu_Index);
        {
            uint32_t e = u + t * 2;
            uint8_t x = (uint8_t)e ^ GAME_VAR(uint8_t, Menu_Serial);
            GAME_VAR(uint16_t, Menu_Serial) ^= (uint16_t)x;
        }
        cl = GAME_VAR(uint8_t, Cursor_Place);
        dl = GAME_VAR(uint8_t, Cursor_Player) & 1;
        cl = (uint8_t)(cl << 1);
        cl |= dl;
        ax = (uint16_t)((cl << 8) | GAME_VAR(uint8_t, Menu_Place));
        cl = GAME_VAR(uint8_t, Cursor_Index) ^ bl;
        bl = GAME_VAR(uint8_t, Menu_Cursor);
        GAME_VAR(uint16_t, Menu_Place) = ax;
        {
            uint32_t edx = GAME_VAR(uint32_t, Menu_Cursor);
            GAME_VAR(uint16_t, Menu_Index) ^= (uint16_t)cl;
            edx = (edx + 1) ^ bl;
            GAME_VAR(uint16_t, Menu_Cursor) ^= (uint16_t)(edx & 0xff);
        }
        CALL(Sound_PlayMenu, 1);
        CALL(Pointer_HideAction);
        return 1;
    }
}
