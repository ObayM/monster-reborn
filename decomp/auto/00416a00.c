#include "../types/bust_up.h"
#include "../pictures.h"

/* Builds "Mege/y/" + file_name, loads the layout with it, and with blocking set arms the duel transition */
GAME_FN(0x416a00, THISCALL, uint32_t, BustUpReaction_ConstructTwoSounds,
        (BustUpReaction *self, uint32_t file_name, uint32_t sound, uint32_t next_sound, uint32_t blocking)) {
    /* the empty allocator only keeps the low byte of the owning object's address */
    uint32_t layout_name_alloc;
    uint32_t prefix_alloc = sound;
    uint32_t file[4];       /* the strings as raw dwords, as the original keeps them */
    uint32_t prefix[4];
    uint32_t joined[4];
    uint32_t groups = ((uint8_t)blocking != 0) ? 2u : 1u;
    uint32_t file_text;
    uint32_t prefix_text;
    Layout *pictures;

    CALL(ScreenObject_Construct, self, groups);

    self->sound = sound;
    self->time = 0;
    self->next_sound = next_sound;
    self->blocking = (uint8_t)blocking;

    pictures = &self->pictures;
    layout_name_alloc = (uint32_t)pictures;

    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;

    pictures->name.alloc = (uint8_t)layout_name_alloc;
    CALL(String_Tidy, &pictures->name, 0u);

    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->picture.obj = 0;
    self->picture.vtbl = ADDR(BustUpPictureRef_Vtable);
    self->picture.prev = 0;
    self->picture.next = 0;
    self->vtbl = ADDR(BustUpReaction_Vtable);

    file_text = CALL(String_Construct, file, file_name, (uint32_t)&layout_name_alloc);
    prefix_text = CALL(String_Construct, prefix, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&prefix_alloc);
    CALL(String_Concat, joined, prefix_text, file_text);

    {
        uint32_t vtable = pictures->list.vtbl;
        uint32_t load = FIELD(uint32_t, (uint8_t *)vtable, 0x00);
        CALL_THIS(load, pictures, joined[0], joined[1], joined[2], joined[3]);
    }

    CALL(String_Tidy, prefix, 1u);
    CALL(String_Tidy, file, 1u);

    uint8_t blocked = self->blocking;
    self->layer = 0xf01;
    if (blocked != 0) {
        uint8_t *transition = (uint8_t *)DuelTransition_Instance;
        if (transition != 0 && FIELD(uint8_t, transition, 4) == 0) {
            FIELD(uint8_t, transition, 5) = 1;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x08) = 3;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x10) = 0x20;
        }
    }

    return (uint32_t)self;
}
