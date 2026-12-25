#include "../types/lan_screen.h"
#include "../types/stage.h"
#include "../types/surface.h"

/* the layout table of the screen's pictures */
#define TABLE(off) FIELD(int32_t, (uint8_t *)self->pictures.list.names, off)

/* per-frame update of visual/UI state, timing entries and display objects */
GAME_FN(0x421630, THISCALL, void, LanScreen_Draw, (LanScreen *self, Surface *target))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL(LanScreen_Update, self);

    uint32_t target_vtbl = target->vtbl;
    uint32_t background = CALL(ImageList_Get, &self->pictures, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)target_vtbl, 0xc), target, background, 0, 0, 0, 0, 0);

    int32_t title_pos = TABLE(0xc);
    uint32_t title = CALL(ImageList_Get, &self->pictures, 1);
    uint32_t title_vtbl = target->vtbl;
    FIELD(uint32_t, frame, 0x24) = title_vtbl;
    int32_t title_x = title_pos / 1000;
    uint32_t title_y = self->slide_y;
    CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, frame, 0x24), 0xc), target, title, (uint32_t)title_x, title_y, 0, 0, 0);

    CALL(TextInput_Draw, self->name_input, target);

    uint32_t bar = CALL(ImageList_Get, &self->pictures, 6);
    VCALL(bar, 0x38, frame + 0x24, frame + 0x30);

    int32_t bar_pos = TABLE(0x34);
    FIELD(uint32_t, frame, 0x10) = (uint32_t)bar_pos;

    int32_t state = (int32_t)self->state;
    int32_t range;
    if (state < 2) {
        range = 4;
    } else if (state == 2) {
        int32_t half_time = (int32_t)self->time / 2;
        int32_t capped = (half_time > 3) ? 3 : half_time;
        range = 3 - capped;
    } else {
        range = 0;
    }
    uint32_t range_low = *(uint32_t *)(uint32_t)(ADDR(LanScreen_RangeLowTable) + range * 4);
    uint32_t range_high = *(uint32_t *)(uint32_t)(ADDR(LanScreen_RangeHighTable) + range * 4);
    uint32_t bar_width = FIELD(uint32_t, frame, 0x24);

    FIELD(uint32_t, frame, 0x38) = range_low;
    FIELD(uint32_t, frame, 0x34) = 0;
    FIELD(uint32_t, frame, 0x3c) = bar_width;
    FIELD(uint32_t, frame, 0x40) = range_high;

    uint32_t bar_picture = CALL(ImageList_Get, &self->pictures, 6);
    FIELD(uint32_t, frame, 0x20) = bar_picture;

    int32_t bar_x = bar_pos / 1000;
    int32_t bar_y = (int32_t)((uint32_t)(bar_pos % 1000) + range_low);
    VCALL(target, 0x8,
              FIELD(uint32_t, frame, 0x20), (uint32_t)bar_x, (uint32_t)bar_y,
              frame + 0x34, 0, 0);

    int32_t side = (int32_t)self->side;
    if (side >= 0) {
        uint32_t side_index = (side == 0) ? 10u : 9u;
        FIELD(uint32_t, frame, 0x24) = side_index;
        uint32_t side_picture = CALL(ImageList_Get, &self->pictures, side_index);
        VCALL(side_picture, 0x38,
                  frame + 0x2c, frame + 0x30);

        uint32_t table = self->pictures.list.names;
        int32_t side_pos = (int32_t)FIELD(uint32_t, (uint8_t *)table, side_index * 8 + 4);
        FIELD(uint32_t, frame, 0x10) = (uint32_t)side_pos;

        int32_t left = (int32_t)FIELD(uint32_t, (uint8_t *)table, 0xc) / 1000;
        int32_t side_x = side_pos / 1000 + left;
        uint32_t side_y = (uint32_t)(side_pos % 1000) + self->slide_y;

        uint32_t side_vtbl = target->vtbl;
        FIELD(uint32_t, frame, 0x24) = side_vtbl;
        uint32_t side_again = CALL(ImageList_Get, &self->pictures, side_index);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, frame, 0x24), 0xc), target, side_again,
                  (uint32_t)side_x, side_y, 0, 0, 0);
    }

    int32_t list_state = (int32_t)self->state;
    if (list_state >= 5) {
        int32_t host_side = (int32_t)self->side;
        if (host_side == 0) {
            uint32_t list_table = self->pictures.list.names;
            FIELD(uint32_t, frame, 0x10) = 0xe;
            FIELD(uint32_t, frame, 0x24) = 0;

            int32_t list_x = (int32_t)FIELD(uint32_t, (uint8_t *)list_table, 0xc) / 1000;
            uint32_t ref = (uint32_t)self->pictures.list.ref.obj;
            FIELD(uint32_t, frame, 0x34) = (uint32_t)list_x;
            FIELD(uint32_t, frame, 0x38) = self->slide_y;

            VCALL(ref, 0, frame + 0x10);

            uint32_t id = FIELD(uint32_t, frame, 0x10);
            VCALL(&self->pictures, 0x8, id, 0xffffffff);

            uint32_t *used = FIELD(uint32_t *, &self->pictures, 0x28);
            used[id] = 0;

            uint32_t images = (uint32_t)self->pictures.list.images.first;
            uint32_t row_picture = FIELD(uint32_t, (uint8_t *)(images + id * 8 + 4), 0);
            VCALL(row_picture, 0x38,
                      frame + 0x2c, frame + 0x1c);

            FIELD(uint32_t, frame, 0x20) = 0;
            FIELD(uint32_t, frame, 0x18) = 0;

            for (;;) {
                uint32_t begin = (uint32_t)self->games.first;
                if (begin == 0) break;
                uint32_t end = (uint32_t)self->games.last;
                uint32_t count = (uint32_t)((int32_t)(end - begin) >> 4);
                uint32_t row = FIELD(uint32_t, frame, 0x18);
                if (row >= count) break;

                uint32_t entry = FIELD(uint32_t,
                    (uint8_t *)(begin + FIELD(uint32_t, frame, 0x20) + 4), 0);
                FIELD(uint32_t, frame, 0x30) = entry;

                if (FIELD(uint32_t, (uint8_t *)entry, 0) != 0) {
                    int32_t row_pos = TABLE(0x74);
                    uint32_t pointed = self->pointed_game;
                    FIELD(uint32_t, frame, 0x10) = (uint32_t)row_pos;

                    if (row == pointed) {
                        if (self->state == 6 ||
                            (GAME_VAR(uint8_t, ADDR(Game_FrameCount)) & 2) != 0) {
                            uint32_t ref2 = (uint32_t)self->pictures.list.ref.obj;
                            uint32_t ref2_vtbl = FIELD(uint32_t, (uint8_t *)ref2, 0);
                            FIELD(uint32_t, frame, 0x14) = 0xe;
                            CALL_THIS(FIELD(uint32_t, (uint8_t *)ref2_vtbl, 0),
                                      (uint8_t *)ref2, frame + 0x14);

                            uint32_t mark_id = FIELD(uint32_t, frame, 0x14);
                            VCALL(&self->pictures, 0x8, mark_id, 0xffffffff);

                            uint32_t *used2 = FIELD(uint32_t *, &self->pictures, 0x28);
                            used2[mark_id] = 0;

                            uint32_t mark_vtbl = target->vtbl;
                            FIELD(uint32_t, frame, 0x28) = mark_vtbl;
                            int32_t mark_pos_x = row_pos / 1000;
                            int32_t mark_pos_y = row_pos % 1000;
                            uint32_t mark_row = FIELD(uint32_t, frame, 0x18);
                            uint32_t mark_offset = mark_row * FIELD(uint32_t, frame, 0x1c);
                            uint32_t mark_y = (uint32_t)mark_pos_y +
                                            FIELD(uint32_t, frame, 0x38) + mark_offset;
                            uint32_t mark_x = (uint32_t)mark_pos_x +
                                             FIELD(uint32_t, frame, 0x34);

                            uint32_t images2 = (uint32_t)self->pictures.list.images.first;
                            uint32_t mark_picture = FIELD(uint32_t,
                                (uint8_t *)(images2 + mark_id * 8 + 4), 0);
                            uint32_t saved_vtbl = FIELD(uint32_t, frame, 0x28);
                            uint32_t mark_target = FIELD(uint32_t, frame, 0x48);
                            CALL_THIS(FIELD(uint32_t, (uint8_t *)saved_vtbl, 0x4c),
                                      (uint8_t *)mark_target, mark_picture,
                                      mark_x, mark_y, 0, 0, 0);
                        }
                    }

                    uint32_t row_now = FIELD(uint32_t, frame, 0x18);
                    int32_t pos_now = (int32_t)FIELD(uint32_t, frame, 0x10);
                    int32_t row_height = (int32_t)FIELD(uint32_t, frame, 0x1c);
                    int32_t row_width = (int32_t)FIELD(uint32_t, frame, 0x2c);
                    int32_t base_x = (int32_t)FIELD(uint32_t, frame, 0x34);
                    uint32_t base_y = FIELD(uint32_t, frame, 0x38);
                    int32_t pos_x = pos_now / 1000;
                    int32_t pos_y = pos_now % 1000;
                    uint32_t row_offset = row_now * (uint32_t)row_height;
                    uint32_t name_y = (uint32_t)(row_height / 2) + base_y +
                                      (uint32_t)pos_y + row_offset;
                    uint32_t name_x = (uint32_t)(row_width / 2) +
                                      (uint32_t)base_x + (uint32_t)pos_x;

                    uint32_t game_entry = FIELD(uint32_t, frame, 0x30);
                    uint32_t name_vtbl = target->vtbl;
                    uint32_t name_target = FIELD(uint32_t, frame, 0x48);
                    CALL_THIS(FIELD(uint32_t, (uint8_t *)name_vtbl, 0x50),
                              (uint8_t *)name_target,
                              game_entry + 0x14, name_x, name_y, 0, 0x100);

                    FIELD(uint32_t, frame, 0x24) =
                        FIELD(uint32_t, frame, 0x24) + 1;
                }

                FIELD(uint32_t, frame, 0x18) =
                    FIELD(uint32_t, frame, 0x18) + 1;
                FIELD(uint32_t, frame, 0x20) =
                    FIELD(uint32_t, frame, 0x20) + 0x10;
            }

            if (FIELD(uint32_t, frame, 0x24) == 0) {
                uint32_t empty_table = self->pictures.list.names;
                uint32_t ref3 = (uint32_t)self->pictures.list.ref.obj;
                FIELD(uint32_t, frame, 0x48) = 0xd;
                int32_t empty_pos = (int32_t)FIELD(uint32_t, (uint8_t *)empty_table, 0x6c);
                FIELD(uint32_t, frame, 0x10) = (uint32_t)empty_pos;

                VCALL(ref3, 0, frame + 0x48);

                uint32_t empty_id = FIELD(uint32_t, frame, 0x48);
                VCALL(&self->pictures, 0x8, empty_id, 0xffffffff);

                uint32_t *used3 = FIELD(uint32_t *, &self->pictures, 0x28);
                used3[empty_id] = 0;

                int32_t empty_x = empty_pos / 1000;
                int32_t empty_y = empty_pos % 1000;
                uint32_t empty_vtbl = target->vtbl;
                FIELD(uint32_t, frame, 0x30) = empty_vtbl;
                uint32_t images3 = (uint32_t)self->pictures.list.images.first;
                uint32_t empty_picture = FIELD(uint32_t,
                    (uint8_t *)(images3 + empty_id * 8 + 4), 0);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)empty_vtbl, 0x8), target,
                          empty_picture, (uint32_t)empty_x, (uint32_t)empty_y, 0, 0, 0);
            }
        } else if (list_state == 7) {
            int32_t wait_pos = TABLE(0x64);
            FIELD(uint32_t, frame, 0x10) = (uint32_t)wait_pos;

            uint32_t wait_vtbl = target->vtbl;
            FIELD(uint32_t, frame, 0x48) = wait_vtbl;
            int32_t wait_x = wait_pos / 1000;
            int32_t wait_y = wait_pos % 1000;
            uint32_t wait_picture = CALL(ImageList_Get, &self->pictures, 0xc);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, frame, 0x48), 0x8), target, wait_picture,
                      (uint32_t)wait_x, (uint32_t)wait_y, 0, 0, 0);
        }
    }

    uint32_t scene_state = self->state;
    if (scene_state == 1 || scene_state == 3) {
        uint32_t message_index = (scene_state == 1) ? 3u : 8u;
        FIELD(uint32_t, frame, 0x48) = message_index;
                int32_t message_pos = TABLE(message_index * 8 + 4);
        FIELD(uint32_t, frame, 0x10) = (uint32_t)message_pos;

        uint32_t ref4 = (uint32_t)self->pictures.list.ref.obj;
        VCALL(ref4, 0, frame + 0x48);

        uint32_t message_id = FIELD(uint32_t, frame, 0x48);
        VCALL(&self->pictures, 0x8, message_id, 0xffffffff);

        uint32_t *used4 = FIELD(uint32_t *, &self->pictures, 0x28);
        used4[message_id] = 0;

        int32_t message_x = message_pos / 1000;
        int32_t message_y = message_pos % 1000;
        uint32_t message_vtbl = target->vtbl;
        FIELD(uint32_t, frame, 0x30) = message_vtbl;
        uint32_t images4 = (uint32_t)self->pictures.list.images.first;
        uint32_t message_picture = FIELD(uint32_t, (uint8_t *)(images4 + message_id * 8 + 4), 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)message_vtbl, 0xc), target,
                  message_picture, (uint32_t)message_x, (uint32_t)message_y, 0, 0, 0);
    }

    if (self->next_scene >= 0) {
        Stage *stage = (Stage *)(self->game + 0x38c);
        SharedRef *back = &stage->layers[1];

        if (back->obj == NULL) {
            uint32_t made = CALL(Surface_MakeNew);
            FIELD(uint32_t, frame, 0x48) = made;
            VCALL(back, 4);
            made = FIELD(uint32_t, frame, 0x48);
            if (made != 0) {
                back->obj = (void *)made;
                back->prev = back;
                back->next = back;
            }
            VCALL(back->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
            ((Surface *)back->obj)->keep_pixels = 1;
        }
        VCALL(back->obj, SURFACE_DRAW, target, 0, 0, 0, 0, 0);

        if (self->next_scene == 4) {
            SharedRef *front = &stage->layers[2];

            if (front->obj == NULL) {
                uint32_t made = CALL(Surface_MakeNew);
                FIELD(uint32_t, frame, 0x48) = made;
                VCALL(front, 4);
                made = FIELD(uint32_t, frame, 0x48);
                if (made != 0) {
                    front->obj = (void *)made;
                    front->prev = front;
                    front->next = front;
                }
                VCALL(front->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
                ((Surface *)front->obj)->keep_pixels = 1;
            }
            VCALL(front->obj, SURFACE_DRAW, target, 0, 0, 0, 0, 0);

            stage = (Stage *)(self->game + 0x38c);
            front = &stage->layers[2];
            if (front->obj == NULL) {
                uint32_t made = CALL(Surface_MakeNew);
                VCALL(front, 4);
                if (made != 0) {
                    front->obj = (void *)made;
                    front->prev = front;
                    front->next = front;
                }
                VCALL(front->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
                ((Surface *)front->obj)->keep_pixels = 1;
            }
            CALL(Surface_FadeRect, front->obj, 0x80, 0);
        }

        CALL(Transition_Start, self->game + 0x38c, 0x20, 0x10, 0, 0x100);
        VCALL(self->scenes, 0, self->next_scene);

        if (CALL(Save_IsReadOnly) == 0)
            CALL(LanScreen_SaveSettings, self);
        CALL(Save_Reload);
    }
}
