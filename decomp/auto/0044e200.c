#include "../types/text_input.h"

/* constructor: clears the fields, builds the sprite and the key bindings, sets 800x600 and appends one zero to cursor_x */
GAME_FN(0x44e200, THISCALL, uint8_t *, TextInput_Construct, (TextInput *self)) {
    Vector *cursor_x = &self->cursor_x;
    uint32_t fill;
    uint32_t *insert;

    uint8_t empty_alloc = ORIG_STACK(uint8_t, 0x13);
    self->active = 0;
    self->text.alloc = empty_alloc;
    self->text.text = NULL;
    self->text.length = 0;
    self->text.room = 0;
    self->cursor = 0;
    self->blink = 0;
    cursor_x->alloc = empty_alloc;
    cursor_x->first = NULL;
    cursor_x->last = NULL;
    cursor_x->end = NULL;

    CALL(TextSprite_Init, self->sprite);
    CALL(TextKeys_Construct, self->keyboard);

    self->x = 0;
    self->color = 0xffffff;
    fill = 0;
    self->y = 0;
    self->width = 800;
    self->height = 600;

    insert = (uint32_t *)cursor_x->last;
    int32_t spare = (int32_t)((uint32_t)cursor_x->end - (uint32_t)insert) >> 2;
    if ((uint32_t)spare >= 1) {
        CALL(Vector_CopyDwordsTo, insert, cursor_x->last, insert + 1);
        uint32_t *at = (uint32_t *)cursor_x->last;
        uint32_t count = 1u - (uint32_t)((int32_t)((uint32_t)at - (uint32_t)insert) >> 2);
        CALL(Vector_FillDwords, at, count, &fill);
        uint32_t *stop = (uint32_t *)cursor_x->last;
        for (uint32_t *p = insert; p != stop; p++)
            *p = fill;
        cursor_x->last = (uint8_t *)((uint32_t)cursor_x->last + 4);
    } else {
        uint32_t grow;
        if (cursor_x->first == NULL) {
            grow = 1;
        } else {
            uint32_t size = (uint32_t)((int32_t)((uint32_t)cursor_x->last - (uint32_t)cursor_x->first) >> 2);
            grow = size;
            if (!(size > 1u))
                grow = 1;
        }

        uint32_t old_size = (uint32_t)CALL(Vector_Size, cursor_x);
        uint32_t room = old_size + grow;
        uint32_t bytes = (((int32_t)room < 0) ? 0u : room) << 2;
        uint32_t *buffer = (uint32_t *)CALL(Mem_Alloc, bytes);

        uint32_t *mid = (uint32_t *)CALL(Vector_CopyDwordsTo, cursor_x->first, insert, buffer);
        CALL(Vector_FillDwords, mid, 1, &fill);
        CALL(Vector_CopyDwordsTo, insert, cursor_x->last, mid + 1);

        CALL(Vector8_DestroyNothing, cursor_x->first, cursor_x->last);
        CALL(Mem_Free, cursor_x->first);

        cursor_x->end = (uint8_t *)((uint32_t)buffer + room * 4);
        uint32_t new_size = (uint32_t)CALL(Vector_Size, cursor_x);
        cursor_x->last = (uint8_t *)((uint32_t)buffer + new_size * 4 + 4);
        cursor_x->first = (uint8_t *)buffer;
    }
    return (uint8_t *)self;
}
