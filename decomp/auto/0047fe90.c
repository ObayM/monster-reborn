#include "../decomp.h"

/* UI control update: fetch cursor position, validate against window/menu, update offsets and notify owner */
GAME_FN(0x47fe90, THISCALL, void, sub_47fe90_47fe90, (uint8_t *self, uint32_t param_2))
{
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t idx;
    int32_t ival;
    uint32_t quo, rem;
    uint32_t r130;
    uint32_t alloc;
    uint32_t objp;
    uint32_t v[4] = { 0, 0, 0, 0 };

    CALL_CDECL(0x45d040, 4);
    CALL_CDECL(0x45d170, param_2, 4);

    if (*(uint8_t *)(self + 0x10) == 0)
        return;

    {
        uint8_t *g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f33e0);
        uint32_t vtbl = *(uint32_t *)g;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 4), g,
                  (uint32_t)(uintptr_t)(gf + 0x14),
                  (uint32_t)(uintptr_t)(gf + 0x10));
    }
    {
        uint8_t *g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f33e0);
        uint32_t vtbl = *(uint32_t *)g;
        uint32_t r = CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0xc), g);
        *(uint8_t *)(gf + 0x18) = (uint8_t)r;
    }

    if (*(uint32_t *)(self + 0x108) != 0) {
        idx = *(uint32_t *)(self + 0x108) + 2;
    } else {
        idx = (uint32_t)(*(uint8_t *)(gf + 0x18)) + 1;
    }

    {
        uint8_t *tab = *(uint8_t **)(self + 0x70);
        ival = *(int32_t *)(tab + idx * 8 + 4);
    }
    quo = (uint32_t)(ival / 1000);
    rem = (uint32_t)(ival % 1000);

    *(uint32_t *)(gf + 0x18) = (uint32_t)((uintptr_t)gf - 0x18);
    *(uint32_t *)(gf + 0x18) = (uint32_t)((uintptr_t)gf - 0x18);

    r130 = CALL_THIS(0x480130, (uint8_t *)(self + 0x68), idx);
    CALL_THIS(0x480180, (uint8_t *)v, r130, 0);

    CALL_THIS(0x54b390, self, v[0], v[1], v[2], v[3], quo, rem);

    {
        uint8_t *g = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f33e0);
        uint32_t r = CALL_THIS(0x54b240, g);
        if ((uint8_t)r != 0) {
            GAME_VAR(uint32_t, 0x5f329c) = (uint32_t)(uintptr_t)(self + 0x68);
            if (*(uint8_t *)(self + 0x10d) != 0) {
                alloc = CALL_CDECL(0x54a1d0, 0x1c);
                *(uint32_t *)(gf + 0x18) = alloc;
                if (alloc != 0) {
                    uint32_t x = *(uint32_t *)(gf + 0x14);
                    uint32_t y = *(uint32_t *)(gf + 0x10);
                    objp = CALL_THIS(0x451f70, (uint8_t *)(uintptr_t)alloc, x, y);
                } else {
                    objp = 0;
                }

                *(uint32_t *)(gf + 0x20) = 0;
                *(uint32_t *)(gf + 0x1c) = 0x5da438;
                *(uint32_t *)(gf + 0x28) = 0;
                *(uint32_t *)(gf + 0x24) = 0;
                CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (uint8_t *)(gf + 0x1c));
                if (objp != 0) {
                    *(uint32_t *)(gf + 0x20) = objp;
                    *(uint32_t *)(gf + 0x28) = (uint32_t)(uintptr_t)(gf + 0x1c);
                    *(uint32_t *)(gf + 0x24) = (uint32_t)(uintptr_t)(gf + 0x1c);
                }
                {
                    uint32_t pos = *(uint32_t *)(self + 0x100);
                    CALL_THIS(0x40c570, (uint8_t *)(self + 0xf8), pos, 1,
                              (uint8_t *)(gf + 0x1c));
                }

                *(uint32_t *)(gf + 0x1c) = 0x5da438;
                {
                    uint32_t next = *(uint32_t *)(gf + 0x24);
                    if (next != 0) {
                        if (next == (uint32_t)(uintptr_t)(gf + 0x1c)) {
                            uint32_t obj = *(uint32_t *)(gf + 0x20);
                            if (obj != 0) {
                                uint32_t ovt = *(uint32_t *)(uintptr_t)obj;
                                uint32_t ofn = *(uint32_t *)(uintptr_t)ovt;
                                CALL_THIS(ofn, (uint8_t *)(uintptr_t)obj, 1);
                            }
                        } else {
                            uint32_t prev = *(uint32_t *)(gf + 0x28);
                            *(uint32_t *)(uintptr_t)(next + 0xc) = prev;
                            prev = *(uint32_t *)(gf + 0x28);
                            next = *(uint32_t *)(gf + 0x24);
                            *(uint32_t *)(uintptr_t)(prev + 0x8) = next;
                        }
                        *(uint32_t *)(gf + 0x28) = 0;
                        *(uint32_t *)(gf + 0x24) = 0;
                    }
                }
                *(uint32_t *)(gf + 0x20) = 0;
                *(uint32_t *)(gf + 0x1c) = 0x5da448;
            }
        }
    }

    if ((uint8_t)CALL_CDECL(0x494030) == 0) {
        if ((int32_t)*(uint32_t *)(gf + 0x10) < 0) {
            CALL_THIS(0x54b5e0, self, 1);
            return;
        }
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da24c)) != *(uint32_t *)(self + 0x24)) {
            CALL_THIS(0x54b5e0, self, 1);
            return;
        }
    } else {
        uint32_t field = 0;
        uint32_t th = CALL_CDECL(0x494470);
        if (th != 0) {
            field = CALL_THIS(0x4a89f0, (uint8_t *)(uintptr_t)th);
        }
        {
            int32_t y = (int32_t)*(uint32_t *)(gf + 0x10);
            if (y >= 0 && y < (int32_t)field) {
                CALL_THIS(0x54b5e0, self, 1);
                return;
            }
        }
    }
    CALL_THIS(0x54b5e0, self, 0);

    {
        uint32_t x = *(uint32_t *)(gf + 0x14);
        uint32_t y = *(uint32_t *)(gf + 0x10);
        uint32_t dx = x - *(uint32_t *)(self + 4);
        uint32_t dy = y - *(uint32_t *)(self + 8);
        uint32_t v30 = *(uint32_t *)(self + 0x3c) + dx;
        uint32_t v34 = *(uint32_t *)(self + 0x38) + dy;

        *(uint32_t *)(self + 0x30) = v30;
        *(uint32_t *)(self + 0x28) = dx;
        *(uint32_t *)(self + 0x2c) = dy;
        *(uint32_t *)(self + 0x34) = v34;

        {
            uint32_t a1 = *(uint32_t *)(self + 0x18);
            uint32_t *obj = (uint32_t *)(uintptr_t)param_2;
            uint32_t vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x4c),
                      (uint8_t *)(uintptr_t)param_2,
                      a1, dx, dy, 0, 0, 0);
        }
    }
}
