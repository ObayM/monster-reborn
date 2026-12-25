#include "../decomp.h"

/* redraws the file list rows, the arrows beside the chosen row, the name box and the two buttons */
GAME_FN(0x472ca0, THISCALL, uint32_t, ListScreen_DrawContents, (uint8_t *self, uint8_t *target)) {
    uint32_t free_slot = 0;
    uint32_t height = 0;
    uint32_t next_slot = 0;
    uint32_t chosen_width = 0;
    uint32_t want_slot = 0;
    uint32_t rect[4];
    uint32_t left_rect[4];
    uint32_t right_rect[4];

    free_slot = 0;

    uint32_t vtbl;
    uint8_t *image_list = *(uint8_t **)(self + 0x60);
    vtbl = *(uint32_t *)image_list;
    CALL_THIS(*(uint32_t *)vtbl, image_list, &free_slot);

    uint32_t taken = free_slot;
    uint8_t *pictures = self + 0x10;
    vtbl = *(uint32_t *)pictures;
    CALL_THIS(*(uint32_t *)(vtbl + 8u), pictures, taken, 0xffffffffu);

    uint8_t *flags = *(uint8_t **)(self + 0x38);
    *(uint32_t *)(flags + taken * 4u) = 0;

    uint8_t *images = *(uint8_t **)(self + 0x70);
    uint8_t *entry = *(uint8_t **)(images + taken * 8u + 4u);
    uint32_t target_vtbl = *(uint32_t *)target;
    CALL_THIS(*(uint32_t *)(target_vtbl + 0xcu), target, entry, 0u, 0u, 0u, 0u, 0u);

    uint8_t *scroll = self + 0xf0;
    vtbl = *(uint32_t *)scroll;
    CALL_THIS(*(uint32_t *)(vtbl + 0x14u), scroll, target);

    uint8_t *list_text = self + 0xf84;
    vtbl = *(uint32_t *)list_text;
    uint8_t *layout = (uint8_t *)CALL_THIS(*(uint32_t *)(vtbl + 8u), list_text);
    uint8_t *bounds = layout + 0x18;
    rect[0] = *(uint32_t *)(bounds + 0u);
    rect[1] = *(uint32_t *)(bounds + 4u);
    rect[2] = *(uint32_t *)(bounds + 8u);
    rect[3] = *(uint32_t *)(bounds + 12u);

    vtbl = *(uint32_t *)scroll;
    uint32_t top_row = CALL_THIS(*(uint32_t *)(vtbl + 0x2cu), scroll);
    uint32_t row_y = top_row * 17u;
    uint32_t row_end = row_y + 0x66u;
    rect[1] = row_y;
    if ((int32_t)rect[3] >= (int32_t)row_end) {
        rect[3] = row_end;
    }
    if ((int32_t)rect[2] >= 0xe4) {
        rect[2] = 0xe4u;
    }

    vtbl = *(uint32_t *)list_text;
    uint32_t target_vtbl2 = *(uint32_t *)target;
    uint32_t layout2 = CALL_THIS(*(uint32_t *)(vtbl + 8u), list_text);
    CALL_THIS(*(uint32_t *)(target_vtbl2 + 0x4cu), target, layout2, 0x3cu, 0x4cu, rect, 0u, 0u);

    if (*(int32_t *)(self + 0x268) != -1) {
        vtbl = *(uint32_t *)scroll;
        uint32_t top_row_a = CALL_THIS(*(uint32_t *)(vtbl + 0x2cu), scroll);
        uint32_t chosen_index = *(uint32_t *)(self + 0x268);
        if ((int32_t)(chosen_index - top_row_a) >= 0) {
            uint32_t chosen_row = *(uint32_t *)(self + 0x268);
            vtbl = *(uint32_t *)scroll;
            uint32_t top_row_b = CALL_THIS(*(uint32_t *)(vtbl + 0x2cu), scroll);
            if ((int32_t)(chosen_row - top_row_b) < 6) {
                uint8_t *widths = *(uint8_t **)(self + 0x278);
                chosen_width = *(uint32_t *)(widths + chosen_row * 4u);

                next_slot = 1;
                image_list = *(uint8_t **)(self + 0x60);
                vtbl = *(uint32_t *)image_list;
                CALL_THIS(*(uint32_t *)vtbl, image_list, &next_slot);

                uint32_t row_slot = next_slot;
                vtbl = *(uint32_t *)pictures;
                CALL_THIS(*(uint32_t *)(vtbl + 8u), pictures, row_slot, 0xffffffffu);

                flags = *(uint8_t **)(self + 0x38);
                *(uint32_t *)(flags + row_slot * 4u) = 0;

                images = *(uint8_t **)(self + 0x70);
                uint8_t *row_picture = *(uint8_t **)(images + row_slot * 8u + 4u);
                vtbl = *(uint32_t *)row_picture;
                CALL_THIS(*(uint32_t *)(vtbl + 0x38u), row_picture, &free_slot, &height);

                int32_t half_width = (int32_t)free_slot / 2;

                left_rect[0] = 0;
                left_rect[1] = 0;
                left_rect[2] = (uint32_t)half_width;
                left_rect[3] = height;

                right_rect[0] = (uint32_t)half_width;
                right_rect[1] = 0;
                right_rect[2] = free_slot;
                right_rect[3] = height;

                uint32_t want_count = 1u + (*(uint32_t *)(self + 0xfe8) != 0);
                want_slot = want_count;
                next_slot = want_count;

                image_list = *(uint8_t **)(self + 0x60);
                vtbl = *(uint32_t *)image_list;
                CALL_THIS(*(uint32_t *)vtbl, image_list, &next_slot);

                uint32_t left_slot = next_slot;
                vtbl = *(uint32_t *)pictures;
                CALL_THIS(*(uint32_t *)(vtbl + 8u), pictures, left_slot, 0xffffffffu);

                flags = *(uint8_t **)(self + 0x38);
                *(uint32_t *)(flags + left_slot * 4u) = 0;

                images = *(uint8_t **)(self + 0x70);
                uint8_t *left_entry = *(uint8_t **)(images + left_slot * 8u + 4u);
                uint32_t target_vtbl3 = *(uint32_t *)target;

                vtbl = *(uint32_t *)scroll;
                uint32_t top_row_c = CALL_THIS(*(uint32_t *)(vtbl + 0x2cu), scroll);
                uint32_t row_offset = *(uint32_t *)(self + 0x268) - top_row_c;
                uint32_t arrow_y = row_offset * 17u + 0x4bu;
                uint32_t arrow_x = 0x39u - (uint32_t)half_width;

                CALL_THIS(*(uint32_t *)(target_vtbl3 + 8u), target, left_entry, arrow_x, arrow_y, left_rect, 0u, 0u);

                if ((int32_t)chosen_width <= 0xe6) {
                    next_slot = want_slot;

                    image_list = *(uint8_t **)(self + 0x60);
                    vtbl = *(uint32_t *)image_list;
                    CALL_THIS(*(uint32_t *)vtbl, image_list, &next_slot);

                    uint32_t right_slot = next_slot;
                    vtbl = *(uint32_t *)pictures;
                    CALL_THIS(*(uint32_t *)(vtbl + 8u), pictures, right_slot, 0xffffffffu);

                    flags = *(uint8_t **)(self + 0x38);
                    *(uint32_t *)(flags + right_slot * 4u) = 0;

                    images = *(uint8_t **)(self + 0x70);
                    uint32_t target_vtbl4 = *(uint32_t *)target;
                    uint8_t *right_entry = *(uint8_t **)(images + right_slot * 8u + 4u);
                    want_slot = (uint32_t)right_entry;

                    vtbl = *(uint32_t *)scroll;
                    uint32_t top_row_d = CALL_THIS(*(uint32_t *)(vtbl + 0x2cu), scroll);
                    uint32_t row_offset2 = *(uint32_t *)(self + 0x268) - top_row_d;
                    uint32_t arrow_y2 = row_offset2 * 17u + 0x4bu;
                    uint32_t arrow_x2 = chosen_width + 0x3du;

                    CALL_THIS(*(uint32_t *)(target_vtbl4 + 8u), target, right_entry, arrow_x2, arrow_y2, right_rect, 0u, 0u);
                }
            }
        }
    }

    *(uint32_t *)(self + 0x2a8) = 0x3cu;
    *(uint32_t *)(self + 0x2ac) = 0xbfu;
    *(uint32_t *)(self + 0x2b0) = 0x199u;
    *(uint32_t *)(self + 0x2b4) = 0xcdu;

    CALL(TextInput_Draw, self + 0x2a8, target);

    uint8_t *ok_button = self + 0xdf4;
    vtbl = *(uint32_t *)ok_button;
    CALL_THIS(*(uint32_t *)(vtbl + 0xcu), ok_button, target);

    uint8_t *cancel_button = self + 0xebc;
    vtbl = *(uint32_t *)cancel_button;
    return CALL_THIS(*(uint32_t *)(vtbl + 0xcu), cancel_button, target);
}
