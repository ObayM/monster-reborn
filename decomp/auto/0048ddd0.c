#include "../types/game.h"
#include "../pictures.h"
#include "../types/tutorial.h"

/* the scratch frame the original keeps on its own stack while hit testing */
struct HitTestFrame {
    uint32_t unused_00;
    uint32_t index;         /* 0x04  menu item index in, picture index out */
    int32_t x;              /* 0x08  cursor */
    int32_t y;              /* 0x0c */
    int32_t width;          /* 0x10  picture under the item */
    int32_t height;         /* 0x14 */
    uint32_t old_selected;  /* 0x18 */
};

/* finds which menu item the cursor is over and shows that item's description balloon */
GAME_FN(0x48ddd0, THISCALL, uint32_t, TutorialMenu_HitTest, (TutorialMenu *menu)) {
    uint32_t frame_count = Game_FrameCount;
    if (frame_count < 0x10)
        return frame_count;

    struct HitTestFrame *frame = (struct HitTestFrame *)guest_frame();
    uint8_t *cursor = (uint8_t *)(uint32_t)Pointer_Object;

    if (FIELD(uint8_t, cursor, 0x40) != 0) {
        uint32_t offset_x = FIELD(uint32_t, cursor, 0x4c);
        uint32_t cursor_x = FIELD(uint32_t, cursor, 0x44);
        uint32_t offset_y = FIELD(uint32_t, cursor, 0x50);
        uint32_t cursor_y = FIELD(uint32_t, cursor, 0x48);
        FIELD(uint32_t, frame, 0x08) = offset_x + cursor_x;
        FIELD(uint32_t, frame, 0x0c) = offset_y + cursor_y;
    } else {
        Game *game = (Game *)(uint32_t)menu->screen.game;
        VCALL(&game->mouse, 4, &frame->x, &frame->y);
    }

    frame->old_selected = (uint32_t)menu->selected;
    uint32_t count = menu->item_count + 1;
    menu->selected = -1;

    if ((int32_t)count > 0) {
        uint32_t i = 0;
        for (;;) {
            uint32_t item = count + i;
            frame->index = item;

            uint32_t *names = (uint32_t *)(uintptr_t)menu->pictures.list.names;
            uint32_t position = names[item * 2 + 1];

            VCALL(menu->pictures.list.ref.obj, 0, &frame->index);

            uint32_t picture_index = frame->index;
            VCALL(&menu->pictures, 8, picture_index, 0xffffffffu);

            picture_index = frame->index;
            uint32_t *picture_flags = (uint32_t *)(uintptr_t)FIELD(uint32_t, menu, 0x44);
            picture_flags[picture_index] = 0;

            picture_index = frame->index;
            OwnedPtr *images = (OwnedPtr *)(uintptr_t)menu->pictures.list.images.first;
            Surface *picture = (Surface *)images[picture_index].ptr;
            VCALL(picture, SURFACE_GET_SIZE, &frame->width, &frame->height);

            int32_t px = (int32_t)position / 1000;
            int32_t x = frame->x;
            int32_t width = frame->width;
            if (px <= x && x < (int32_t)((uint32_t)px + (uint32_t)width)) {
                int32_t py = (int32_t)position % 1000;
                int32_t y = frame->y;
                int32_t height = frame->height;
                if (py <= y && y < (int32_t)((uint32_t)py + (uint32_t)height)) {
                    menu->selected = (int32_t)i;
                    break;
                }
            }

            i++;
            count = menu->item_count + 1;
            if ((int32_t)i >= (int32_t)count)
                break;
        }
    }

    uint32_t new_selected = (uint32_t)menu->selected;
    if (new_selected == frame->old_selected)
        return new_selected;

    if (new_selected > 3) {
        menu->balloon.active = 0;
        return new_selected;
    }

    uint32_t y, mode;
    if (new_selected < 2) {
        y = 500;
        mode = 0;
    } else {
        y = 100;
        mode = 1;
    }

    uint32_t text = CALL(Dialog_Text, new_selected + 0x105e);
    return CALL(Balloon_Show, &menu->balloon, 0x104, y, text, mode, 0);
}
