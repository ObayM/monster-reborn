#include "../decomp.h"

/* builds a text item for one HUD slot: allocates id, binds it, clears its entry, returns the item object */
static uint32_t Hud_AllocBind(uint8_t *g, uint32_t id)
{
    uint32_t slot = id;
    uint32_t allocobj = FIELD(uint32_t, g, 0x50);
    uint32_t avt = FIELD(uint32_t, (uint8_t *)(uintptr_t)allocobj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)avt, 0), (void *)(uintptr_t)allocobj, &slot);
    uint32_t gvt = FIELD(uint32_t, g, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)gvt, 8), (void *)(uintptr_t)g, slot, 0xffffffffu);
    uint32_t arr = FIELD(uint32_t, g, 0x28);
    FIELD(uint32_t, (uint8_t *)(uintptr_t)arr, slot * 4) = 0;
    uint32_t tbl = FIELD(uint32_t, g, 0x60);
    return FIELD(uint32_t, (uint8_t *)(uintptr_t)tbl, slot * 8 + 4);
}

static void Hud_Measure(uint32_t obj, uint32_t *w, uint32_t *h)
{
    uint32_t vt = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x38), (void *)(uintptr_t)obj, w, h);
}

static uint32_t Hud_PosX(uint8_t *sp, uint32_t w)
{
    int32_t half = (int32_t)w / 2;
    return FIELD(uint32_t, sp, 0x18) - (uint32_t)half + FIELD(uint32_t, sp, 0x14);
}

static uint32_t Hud_PosY(uint8_t *sp, uint32_t h)
{
    int32_t half = (int32_t)h / 2;
    return FIELD(uint32_t, sp, 0x20) - (uint32_t)half + FIELD(uint32_t, sp, 0x1c);
}

static uint32_t Hud_DrawW(uint32_t rend, uint32_t obj, uint32_t x, uint32_t y, uint32_t w)
{
    uint32_t vt = FIELD(uint32_t, (uint8_t *)(uintptr_t)rend, 0);
    return CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x48),
                     (void *)(uintptr_t)rend, obj, x, y, w, 0u, 0u, 0u);
}

static uint32_t Hud_Draw(uint32_t rend, uint32_t obj, uint32_t x, uint32_t y)
{
    uint32_t vt = FIELD(uint32_t, (uint8_t *)(uintptr_t)rend, 0);
    return CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x4c),
                     (void *)(uintptr_t)rend, obj, x, y, 0u, 0u, 0u);
}

GAME_FN(0x43e9c0, THISCALL, uint32_t, sub_43e9c0, (uint32_t self, uint32_t renderer))
{
    uint8_t *sp = (uint8_t *)(uintptr_t)self;
    uint8_t *g;
    uint32_t W, H;
    uint32_t obj, x, y;
    uint32_t type;

    g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
    obj = Hud_AllocBind(g, FIELD(uint32_t, sp, 0x30) << 2);
    Hud_Measure(obj, &W, &H);

    type = FIELD(uint32_t, sp, 0x30);
    if (type == 3) {
        if (FIELD(uint32_t, sp, 0x28) != 0 || FIELD(uint32_t, sp, 0x2c) != 0) {
            g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
            obj = Hud_AllocBind(g, 15u);
            Hud_Measure(obj, &W, &H);
            if (FIELD(uint8_t, sp, 0x25) == 0 && FIELD(uint32_t, sp, 0x2c) == 0) {
                int32_t tmp = (int32_t)(FIELD(uint32_t, sp, 0x28) << 4);
                uint32_t w;
                if (tmp > 0x100) tmp = 0x100;
                w = (uint32_t)tmp;
                g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
                obj = Hud_AllocBind(g, FIELD(uint32_t, sp, 0x30) * 4 + 3);
                x = Hud_PosX(sp, W);
                y = Hud_PosY(sp, H) + 3u;
                Hud_DrawW(renderer, obj, x, y, w);
            } else {
                g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
                obj = Hud_AllocBind(g, FIELD(uint32_t, sp, 0x30) * 4 + 4);
                x = Hud_PosX(sp, W);
                y = Hud_PosY(sp, H) + 3u;
                Hud_Draw(renderer, obj, x, y);
            }
        }
        g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
        obj = Hud_AllocBind(g, FIELD(uint32_t, sp, 0x30) * 4 + 1);
        Hud_Measure(obj, &W, &H);

        if (FIELD(uint32_t, sp, 0x28) != 0 || FIELD(uint32_t, sp, 0x2c) != 0) {
            g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
            obj = Hud_AllocBind(g, FIELD(uint32_t, sp, 0x30) * 4 + 2);
            x = Hud_PosX(sp, W);
            y = Hud_PosY(sp, H) - 9u;
            Hud_Draw(renderer, obj, x, y);

            g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
            obj = Hud_AllocBind(g, FIELD(uint32_t, sp, 0x30) * 4 + 2);
            x = Hud_PosX(sp, W);
            y = Hud_PosY(sp, H) + 0xeu;
            Hud_Draw(renderer, obj, x, y);
        } else {
            if (FIELD(uint32_t, sp, 0x34) == 0) {
                g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
                obj = Hud_AllocBind(g, FIELD(uint32_t, sp, 0x30) * 4 + 1);
                x = Hud_PosX(sp, W);
                y = Hud_PosY(sp, H) - 9u;
                Hud_Draw(renderer, obj, x, y);
            }
            g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
            obj = Hud_AllocBind(g, FIELD(uint32_t, sp, 0x30) * 4 + 1);
            x = Hud_PosX(sp, W);
            y = Hud_PosY(sp, H) + 0xeu;
            Hud_Draw(renderer, obj, x, y);
        }

        if (FIELD(uint32_t, sp, 0x2c) != 0)
            FIELD(uint32_t, sp, 0x2c) -= 0x40u;
        return 0;
    }

    if (FIELD(uint32_t, sp, 0x2c) != 0) {
        FIELD(uint32_t, sp, 0x2c) -= 0x20u;
        g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
        obj = Hud_AllocBind(g, type * 4 + 3);
        x = Hud_PosX(sp, W);
        y = Hud_PosY(sp, H);
        Hud_Draw(renderer, obj, x, y);

        {
            int32_t q = (int32_t)(0xe0u - FIELD(uint32_t, sp, 0x2c)) / 32;
            uint32_t id2;
            if (q > 3) q = 3;
            id2 = (uint32_t)q + 0x11u;

            g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
            obj = Hud_AllocBind(g, id2);
            Hud_Measure(obj, &W, &H);

            g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
            {
                uint32_t tbl2 = FIELD(uint32_t, g, 8);
                uint32_t val = FIELD(uint32_t, (uint8_t *)(uintptr_t)tbl2, (FIELD(uint32_t, sp, 0x30) << 5) + 0x14);
                obj = Hud_AllocBind(g, id2);
                x = Hud_PosX(sp, W) + val;
                y = Hud_PosY(sp, H);
                return Hud_Draw(renderer, obj, x, y);
            }
        }
    }

    if (FIELD(uint32_t, sp, 0x28) != 0) {
        if (FIELD(uint8_t, sp, 0x25) != 0) {
            g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
            obj = Hud_AllocBind(g, type * 4 + 3);
        } else {
            g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
            obj = Hud_AllocBind(g, type * 4 + 2);
        }
    } else {
        g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f302c);
        obj = Hud_AllocBind(g, type * 4 + 1);
    }
    x = Hud_PosX(sp, W);
    y = Hud_PosY(sp, H);
    return Hud_Draw(renderer, obj, x, y);
}
