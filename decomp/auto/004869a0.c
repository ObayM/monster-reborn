#include "../types/duel_list.h"

/* one frame of scroll bar state: dragging the knob, and repeating while an arrow is held */
GAME_FN(0x4869a0, THISCALL, uint32_t, ScrollBar_Update, (ScrollBar *scroll)) {
    uint32_t mouse_ref[4];
    uint32_t press_ref[4];
    int32_t mouse_y, mouse_x;
    uint32_t owner, game;
    uint8_t pointed;

    if (scroll->shown == 0) {
        return 0;
    }

    owner = CALL_THIS(((uint32_t *)scroll->control.vtbl)[0x24 / 4], scroll, mouse_ref);
    game = FIELD(uint32_t, owner, 4);
    CALL_THIS(((uint32_t *)*(uint32_t *)game)[0x04 / 4], game, &mouse_x, &mouse_y);
    mouse_ref[0] = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, mouse_ref);

    mouse_x = mouse_x - (scroll->control.x + scroll->control.origin_x);
    mouse_y = mouse_y - (scroll->control.y + scroll->control.origin_y);
    if ((uint8_t)scroll->unknown_50 != 0) {
        int32_t across = mouse_x;
        mouse_x = mouse_y;
        mouse_y = across;
    }

    VCALL(scroll, CONTROL_UPDATE);
    scroll->reported_part = 0;
    owner = CALL_THIS(((uint32_t *)scroll->control.vtbl)[0x24 / 4], scroll, mouse_ref);
    game = FIELD(uint32_t, owner, 4);
    pointed = (uint8_t)CALL_THIS(((uint32_t *)*(uint32_t *)game)[0x0c / 4], game);
    mouse_ref[0] = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, mouse_ref);

    if (pointed == 0) {
        scroll->drag_mode = 0;
        scroll->drag_position = 0;
        scroll->unknown_34 = -1;
        return 0;
    }

    if (scroll->drag_mode == 3) {
        int32_t position, room;
        scroll->pointed_part = 3;
        position = mouse_y - (scroll->arrow_width + scroll->unknown_34);
        if (position <= 0) {
            scroll->drag_position = 0;
            scroll->value = scroll->minimum;
            return 0;
        }
        room = scroll->track_width - scroll->knob_width;
        if (position >= room) {
            scroll->drag_position = room;
            scroll->value = scroll->maximum;
            return 0;
        }
        {
            int32_t low = scroll->minimum;
            int32_t span = scroll->maximum - low;
            scroll->drag_position = position;
            span = span * position;
            scroll->value = (room / 2 + span) / room + low;
        }
        return 0;
    }

    if (scroll->pointed_part != 0) {
        owner = CALL_THIS(((uint32_t *)scroll->control.vtbl)[0x24 / 4], scroll, mouse_ref);
        game = FIELD(uint32_t, owner, 4);
        pointed = (uint8_t)CALL_THIS(((uint32_t *)*(uint32_t *)game)[0x2c / 4], game);
        mouse_ref[0] = ADDR(MouseRef_Vtable);
        CALL(SharedRef_Unlink, mouse_ref);
        if (pointed != 0) {
            owner = CALL_THIS(((uint32_t *)scroll->control.vtbl)[0x24 / 4], scroll, press_ref);
            game = FIELD(uint32_t, owner, 4);
            CALL_THIS(((uint32_t *)*(uint32_t *)game)[0x18 / 4], game);
            press_ref[0] = ADDR(MouseRef_Vtable);
            CALL(SharedRef_Unlink, press_ref);
            scroll->unknown_38 = 0;
            scroll->drag_mode = scroll->pointed_part;
            if (scroll->pointed_part == 3) {
                scroll->unknown_34 = mouse_y - scroll->arrow_width - scroll->drag_position;
            }
        }
    }

    {
        int32_t part = scroll->pointed_part;
        int32_t count;
        if (scroll->drag_mode != part) {
            return 0;
        }
        count = scroll->unknown_38;
        if ((count & 0xf) == 0) {
            int32_t moved;
            switch (part) {
            case 1:
                if (scroll->shown) {
                    scroll->value += (scroll->value < scroll->maximum) ? 1 : 0;
                }
                break;
            case -1:
                if (scroll->shown) {
                    scroll->value -= (scroll->value > scroll->minimum) ? 1 : 0;
                }
                break;
            case 2:
                if (scroll->shown) {
                    moved = scroll->unknown_60 + scroll->value;
                    if (!(moved < scroll->maximum)) moved = scroll->maximum;
                    scroll->value = moved;
                }
                break;
            case -2:
                if (scroll->shown) {
                    moved = scroll->value - scroll->unknown_60;
                    if (!(moved > scroll->minimum)) moved = scroll->minimum;
                    scroll->value = moved;
                }
                break;
            }
        }
        scroll->reported_part = part;
        scroll->unknown_38 = count + (count < 0x10 ? 1 : 0);
    }
    return 0;
}
