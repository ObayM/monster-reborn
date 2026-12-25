#include "../pictures.h"

/* UI control update: fetch cursor, validate against window/menu, update offsets and notify owner */
GAME_FN(0x47fe90, THISCALL, void, Pointer_Draw, (uint8_t *self, uint32_t screen))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t index;
    uint32_t hotspot_y, hotspot_x;
    uint32_t picture;
    uint32_t allocation;
    uint32_t effect;
    uint32_t picture_ref[4] = {0, 0, 0, 0};

    CALL(ScreenObject_UpdateAll, 4);
    CALL(ScreenObject_DrawAll, screen, 4);

    if (*(uint8_t *)(self + 0x10) == 0)
        return;

    {
        uint8_t *mouse = (uint8_t *)(uintptr_t)(uint32_t)Mouse_Object;
        uint32_t vtbl = *(uint32_t *)mouse;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 4), mouse,
                  (uint32_t)(uintptr_t)(frame + 0x14),
                  (uint32_t)(uintptr_t)(frame + 0x10));
    }
    {
        uint8_t *mouse = (uint8_t *)(uintptr_t)(uint32_t)Mouse_Object;
        uint32_t vtbl = *(uint32_t *)mouse;
        uint32_t state = CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0xc), mouse);
        *(uint8_t *)(frame + 0x18) = (uint8_t)state;
    }

    if (*(uint32_t *)(self + 0x108) != 0) {
        index = *(uint32_t *)(self + 0x108) + 2;
    } else {
        index = (uint32_t)(*(uint8_t *)(frame + 0x18)) + 1;
    }

    {
        uint8_t *hotspot_table = *(uint8_t **)(self + 0x70);
        int32_t hotspot = *(int32_t *)(hotspot_table + index * 8 + 4);
        hotspot_y = (uint32_t)(hotspot / 1000);
        hotspot_x = (uint32_t)(hotspot % 1000);
    }

    picture = CALL(Pointer_GetPicture, (uint8_t *)(self + 0x68), index);
    CALL(SharedRef_ConstructLayer, (uint8_t *)picture_ref, picture, 0);
    CALL(SoftCursor_SetPicture, self, picture_ref[0], picture_ref[1], picture_ref[2], picture_ref[3],
         hotspot_y, hotspot_x);

    {
        uint8_t *mouse = (uint8_t *)(uintptr_t)(uint32_t)Mouse_Object;
        uint32_t clicked = CALL(MouseState_IsLeftClicked, mouse);
        if ((uint8_t)clicked != 0) {
            ClickEffect_Pictures = (uint32_t)(uintptr_t)(self + 0x68);
            if (*(uint8_t *)(self + 0x10d) != 0) {
                allocation = CALL(Mem_Alloc, 0x1c);
                if (allocation != 0) {
                    effect = CALL(ClickEffect_Construct, (uint8_t *)(uintptr_t)allocation,
                                  *(uint32_t *)(frame + 0x14),
                                  *(uint32_t *)(frame + 0x10));
                } else {
                    effect = 0;
                }

                *(uint32_t *)(frame + 0x20) = 0;
                *(uint32_t *)(frame + 0x1c) = ADDR(EffectRef_Vtable);
                *(uint32_t *)(frame + 0x28) = 0;
                *(uint32_t *)(frame + 0x24) = 0;
                CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), (uint8_t *)(frame + 0x1c));
                if (effect != 0) {
                    *(uint32_t *)(frame + 0x20) = effect;
                    *(uint32_t *)(frame + 0x28) = (uint32_t)(uintptr_t)(frame + 0x1c);
                    *(uint32_t *)(frame + 0x24) = (uint32_t)(uintptr_t)(frame + 0x1c);
                }
                {
                    uint32_t pos = *(uint32_t *)(self + 0x100);
                    CALL(Vector_InsertEffectRefs, (uint8_t *)(self + 0xf8), pos, 1,
                         (uint8_t *)(frame + 0x1c));
                }

                *(uint32_t *)(frame + 0x1c) = ADDR(EffectRef_Vtable);
                {
                    uint32_t next = *(uint32_t *)(frame + 0x24);
                    if (next != 0) {
                        if (next == (uint32_t)(uintptr_t)(frame + 0x1c)) {
                            uint32_t obj = *(uint32_t *)(frame + 0x20);
                            if (obj != 0) {
                                uint32_t obj_vtbl = *(uint32_t *)(uintptr_t)obj;
                                CALL_THIS(*(uint32_t *)(uintptr_t)obj_vtbl,
                                          (uint8_t *)(uintptr_t)obj, 1);
                            }
                        } else {
                            uint32_t prev = *(uint32_t *)(frame + 0x28);
                            *(uint32_t *)(uintptr_t)(next + 0xc) = prev;
                            prev = *(uint32_t *)(frame + 0x28);
                            next = *(uint32_t *)(frame + 0x24);
                            *(uint32_t *)(uintptr_t)(prev + 8) = next;
                        }
                        *(uint32_t *)(frame + 0x28) = 0;
                        *(uint32_t *)(frame + 0x24) = 0;
                    }
                }
                *(uint32_t *)(frame + 0x20) = 0;
                *(uint32_t *)(frame + 0x1c) = ADDR(BaseRef_Vtable);
            }
        }
    }

    if ((uint8_t)CALL(Window_GetFullscreen) == 0) {
        if ((int32_t)*(uint32_t *)(frame + 0x10) < 0) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
        if (WIN32(GetActiveWindow) != *(uint32_t *)(self + 0x24)) {
            CALL(SoftCursor_SetHidden, self, 1);
            return;
        }
    } else {
        uint32_t menu_height = 0;
        uint32_t display = CALL(ThreadTable_GetDisplay);
        if (display != 0) {
            menu_height = CALL(Display_GetMenuHeight, (uint8_t *)(uintptr_t)display);
        }
        {
            int32_t y = (int32_t)*(uint32_t *)(frame + 0x10);
            if (y >= 0 && y < (int32_t)menu_height) {
                CALL(SoftCursor_SetHidden, self, 1);
                return;
            }
        }
    }
    CALL(SoftCursor_SetHidden, self, 0);

    {
        uint32_t x = *(uint32_t *)(frame + 0x14);
        uint32_t y = *(uint32_t *)(frame + 0x10);
        uint32_t dx = x - *(uint32_t *)(self + 4);
        uint32_t dy = y - *(uint32_t *)(self + 8);
        uint32_t cursor_x = *(uint32_t *)(self + 0x3c) + dx;
        uint32_t cursor_y = *(uint32_t *)(self + 0x38) + dy;

        *(uint32_t *)(self + 0x30) = cursor_x;
        *(uint32_t *)(self + 0x28) = dx;
        *(uint32_t *)(self + 0x2c) = dy;
        *(uint32_t *)(self + 0x34) = cursor_y;

        {
            uint32_t field_18 = *(uint32_t *)(self + 0x18);
            uint8_t *object = (uint8_t *)(uintptr_t)screen;
            uint32_t vtbl = *(uint32_t *)object;
            CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x4c), object,
                      field_18, dx, dy, 0, 0, 0);
        }
    }
}
