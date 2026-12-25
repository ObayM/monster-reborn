#include "../decomp.h"

/* UI control update: fetch cursor, validate against window/menu, update offsets and notify owner */
GAME_FN(0x47fe90, THISCALL, void, Pointer_Draw, (uint8_t *self, uint32_t param_2))
{
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t idx;
    uint32_t quo, rem;
    uint32_t r130;
    uint32_t alloc;
    uint32_t objp;
    uint32_t buf[4] = {0, 0, 0, 0};

    CALL(ScreenObject_UpdateAll, 4);
    CALL(ScreenObject_DrawAll, param_2, 4);

    if (*(uint8_t *)(self + 0x10) == 0)
        return;

    {
        uint8_t *g = (uint8_t *)(uintptr_t)(uint32_t)Mouse_Object;
        uint32_t vtbl = *(uint32_t *)g;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 4), g,
                  (uint32_t)(uintptr_t)(gf + 0x14),
                  (uint32_t)(uintptr_t)(gf + 0x10));
    }
    {
        uint8_t *g = (uint8_t *)(uintptr_t)(uint32_t)Mouse_Object;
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
        int32_t val = *(int32_t *)(tab + idx * 8 + 4);
        quo = (uint32_t)(val / 1000);
        rem = (uint32_t)(val % 1000);
    }

    r130 = CALL(Pointer_GetPicture, (uint8_t *)(self + 0x68), idx);
    CALL(SharedRef_ConstructLayer, (uint8_t *)buf, r130, 0);
    CALL(SoftCursor_SetPicture, self, buf[0], buf[1], buf[2], buf[3], quo, rem);

    {
        uint8_t *g = (uint8_t *)(uintptr_t)(uint32_t)Mouse_Object;
        uint32_t r = CALL(MouseState_IsLeftClicked, g);
        if ((uint8_t)r != 0) {
            ClickEffect_Pictures = (uint32_t)(uintptr_t)(self + 0x68);
            if (*(uint8_t *)(self + 0x10d) != 0) {
                alloc = CALL(Mem_Alloc, 0x1c);
                if (alloc != 0) {
                    objp = CALL(ClickEffect_Construct, (uint8_t *)(uintptr_t)alloc,
                                     *(uint32_t *)(gf + 0x14),
                                     *(uint32_t *)(gf + 0x10));
                } else {
                    objp = 0;
                }

                *(uint32_t *)(gf + 0x20) = 0;
                *(uint32_t *)(gf + 0x1c) = ADDR(EffectRef_Vtable);
                *(uint32_t *)(gf + 0x28) = 0;
                *(uint32_t *)(gf + 0x24) = 0;
                CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), (uint8_t *)(gf + 0x1c));
                if (objp != 0) {
                    *(uint32_t *)(gf + 0x20) = objp;
                    *(uint32_t *)(gf + 0x28) = (uint32_t)(uintptr_t)(gf + 0x1c);
                    *(uint32_t *)(gf + 0x24) = (uint32_t)(uintptr_t)(gf + 0x1c);
                }
                {
                    uint32_t pos = *(uint32_t *)(self + 0x100);
                    CALL(Vector_InsertEffectRefs, (uint8_t *)(self + 0xf8), pos, 1,
                              (uint8_t *)(gf + 0x1c));
                }

                *(uint32_t *)(gf + 0x1c) = ADDR(EffectRef_Vtable);
                {
                    uint32_t next = *(uint32_t *)(gf + 0x24);
                    if (next != 0) {
                        if (next == (uint32_t)(uintptr_t)(gf + 0x1c)) {
                            uint32_t obj = *(uint32_t *)(gf + 0x20);
                            if (obj != 0) {
                                uint32_t ovt = *(uint32_t *)(uintptr_t)obj;
                                CALL_THIS(*(uint32_t *)(uintptr_t)ovt,
                                          (uint8_t *)(uintptr_t)obj, 1);
                            }
                        } else {
                            uint32_t prev = *(uint32_t *)(gf + 0x28);
                            *(uint32_t *)(uintptr_t)(next + 0xc) = prev;
                            prev = *(uint32_t *)(gf + 0x28);
                            next = *(uint32_t *)(gf + 0x24);
                            *(uint32_t *)(uintptr_t)(prev + 8) = next;
                        }
                        *(uint32_t *)(gf + 0x28) = 0;
                        *(uint32_t *)(gf + 0x24) = 0;
                    }
                }
                *(uint32_t *)(gf + 0x20) = 0;
                *(uint32_t *)(gf + 0x1c) = ADDR(BaseRef_Vtable);
            }
        }
    }

    if ((uint8_t)CALL(Window_GetFullscreen) == 0) {
        if ((int32_t)*(uint32_t *)(gf + 0x10) < 0) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
        if (WIN32(GetActiveWindow) != *(uint32_t *)(self + 0x24)) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
    } else {
        uint32_t field = 0;
        uint32_t th = CALL(ThreadTable_GetDisplay);
        if (th != 0) {
            field = CALL(Display_GetMenuHeight, (uint8_t *)(uintptr_t)th);
        }
        {
            int32_t y = (int32_t)*(uint32_t *)(gf + 0x10);
            if (y >= 0 && y < (int32_t)field) {
                CALL(SoftCursor_SetHidden, self, 1);
                return;
            }
        }
    }
    CALL(SoftCursor_SetHidden, self, 0);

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
            uint8_t *obj = (uint8_t *)(uintptr_t)param_2;
            uint32_t vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x4c), obj,
                      a1, dx, dy, 0, 0, 0);
        }
    }
}
